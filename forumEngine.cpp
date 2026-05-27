#include "ForumEngine.hpp"
#include <fstream>
#include <algorithm>
#include <map>

int User::userCount = 0; 

ForumEngine::ForumEngine() {
    threads.push_back(ForumThread("Відеоігри та Кіберспорт (CS2)"));
    threads.push_back(ForumThread("Об'єктно-Орієнтоване Програмування"));
    threads.push_back(ForumThread("Апаратне забезпечення та Периферія"));
}

bool ForumEngine::registerUser(const User& u) {
    // Проходимо по всіх існуючих користувачах і шукаємо збіги
    for (const auto& existingUser : users) {
        if (existingUser.getID() == u.getID()) {
            cout << "\n[Помилка]: Користувач з ID " << u.getID() << " вже існує!" << endl;
            return false; 
        }
        if (existingUser.getName() == u.getName()) {
            cout << "\n[Помилка]: Користувач з нікнеймом '" << u.getName() << "' вже існує!" << endl;
            return false; 
        }
    }
    // Якщо дублікатів не знайдено, додаємо нового користувача
    users.push_back(u);
    return true; 
}
vector<ForumThread>& ForumEngine::getThreads() { return threads; }

User* ForumEngine::findUser(const string& name) {
    for (auto& u : users) if (u.getName() == name) return &u;
    return nullptr;
}

void ForumEngine::printUsersTable() const {
    cout << "\n=== ТАБЛИЦЯ КОРИСТУВАЧІВ ===" << endl;
    for (const auto& u : users) {
        u.printProfile();
    }
}

// --- БЛОК АНАЛІТИЧНИХ ЗАПИТІВ ---

void ForumEngine::printTopThreads() const {
    cout << "\n=== ТОП НАЙПОПУЛЯРНІШИХ ГІЛОК ФОРУМУ ===" << endl;
    vector<const ForumThread*> sortedThreads;
    for (const auto& t : threads) sortedThreads.push_back(&t);
    
    sort(sortedThreads.begin(), sortedThreads.end(), [](const ForumThread* a, const ForumThread* b) {
        return a->getContents().size() > b->getContents().size();
    });

    for(size_t i = 0; i < min((size_t)3, sortedThreads.size()); ++i) {
        cout << i + 1 << ". " << sortedThreads[i]->getName() 
             << " (Кількість повідомлень: " << sortedThreads[i]->getContents().size() << ")" << endl;
    }
}

void ForumEngine::printDebtors() const {
    cout << "\n=== СПИСОК КОРИСТУВАЧІВ З НЕГАТИВНОЮ РЕПУТАЦІЄЮ (БОРЖНИКИ) ===" << endl;
    int count = 0;
    for (const auto& u : users) {
        if (u.getReputation() < 0) {
            u.printProfile();
            count++;
        }
    }
    if (count == 0) cout << "На форумі немає користувачів із негативною репутацією." << endl;
    else cout << "Загальна кількість боржників: " << count << endl;
}

void ForumEngine::analyzeUserProfile(const string& username) const {
    cout << "\n=== АНАЛІТИЧНЕ ДОСЬЄ НА КОРИСТУВАЧА: " << username << " ===" << endl;
    bool userFound = false;
    for (const auto& u : users) {
        if (u.getName() == username) {
            u.printProfile();
            userFound = true;
            break;
        }
    }
    if (!userFound) {
        cout << "Користувача не знайдено в базі!" << endl;
        return;
    }

    int postsCreated = 0, repliesCreated = 0, repliesReceived = 0;
    for (const auto& t : threads) {
        for (const auto& c : t.getContents()) {
            if (c->getAuthor() == username) {
                if (dynamic_cast<Post*>(c)) postsCreated++;
                else if (dynamic_cast<Reply*>(c)) repliesCreated++;
            }
            Reply* r = dynamic_cast<Reply*>(c);
            if (r && r->getReplyTo() == username) repliesReceived++;
        }
    }
    cout << "Створено авторських постів: " << postsCreated << endl;
    cout << "Написано коментарів (відповідей): " << repliesCreated << endl;
    cout << "Отримано відповідей від інших учасників: " << repliesReceived << endl;
}

void ForumEngine::searchByTag(const string& targetTag) const {
    cout << "\n--- Результати фільтрації за тегом: #" << targetTag << " ---" << endl;
    bool found = false;
    for (const auto& t : threads) {
        for (const auto& c : t.getContents()) {
            Post* p = dynamic_cast<Post*>(c);
            if (p && p->getTag() == targetTag) { p->printInfo(); found = true; }
        }
    }
    if (!found) cout << "Постів із таким тегом не знайдено." << endl;
}

void ForumEngine::printTopActiveUsers() const {
    cout << "\n=== ТОП-3 НАЙАКТИВНІШИХ ДОПИСУВАЧІВ ===" << endl;
    map<string, int> activity; 
    for (const auto& t : threads) {
        for (const auto& c : t.getContents()) activity[c->getAuthor()]++;
    }

    vector<pair<string, int>> sortedUsers(activity.begin(), activity.end());
    sort(sortedUsers.begin(), sortedUsers.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    for (size_t i = 0; i < min((size_t)3, sortedUsers.size()); ++i) {
        cout << i + 1 << ". " << sortedUsers[i].first << " (Публікацій: " << sortedUsers[i].second << ")" << endl;
    }
}

void ForumEngine::printTopRatedPosts() const {
    cout << "\n=== ТОП-5 НАЙРЕЙТИНГОВІШИХ ПУБЛІКАЦІЙ ФОРУМУ ===" << endl;
    vector<const Content*> allContent;
    
    // Збираємо весь контент з усіх гілок
    for (const auto& t : threads) {
        for (const auto& c : t.getContents()) allContent.push_back(c);
    }

    // Сортуємо за спаданням рейтингу
    sort(allContent.begin(), allContent.end(), [](const Content* a, const Content* b) {
        return a->getReputation() > b->getReputation();
    });

    // Виводимо ТОП-5
    for (size_t i = 0; i < min((size_t)5, allContent.size()); ++i) {
        cout << "#" << i + 1 << " [Рейтинг: " << allContent[i]->getReputation() << "] ";
        
        // Визначаємо тип контенту (Пост чи Коментар), щоб дістати специфічні дані
        if (const Post* p = dynamic_cast<const Post*>(allContent[i])) {
            cout << "Пост: \"" << p->getTitle() << "\" ";
        } 
        else if (const Reply* r = dynamic_cast<const Reply*>(allContent[i])) {
            // Для коментарів виводимо скорочений текст
            string shortText = r->getText();
            if (shortText.length() > 25) shortText = shortText.substr(0, 25) + "...";
            cout << "Коментар: \"" << shortText << "\" ";
        }
        
        cout << "(від " << allContent[i]->getAuthor() << ")" << endl;
    }
}

void ForumEngine::printMostActiveThread() const {
    if (threads.empty()) return;
    auto maxIt = max_element(threads.begin(), threads.end(), [](const ForumThread& a, const ForumThread& b) {
        return a.getContents().size() < b.getContents().size();
    });
    cout << "\n=== НАЙАКТИВНІША ГІЛКА ===\nНазва: " << maxIt->getName() 
         << " (Повідомлень: " << maxIt->getContents().size() << ")" << endl;
}

void ForumEngine::printRepliesToUserWithPosts(const string& username) const {
    cout << "\n=== УСІ ВІДПОВІДІ (РЕПЛАЇ), НАПИСАНІ КОРИСТУВАЧУ: " << username << " ===" << endl;
    bool found = false;

    // Проходимо по всіх гілках форуму
    for (const auto& t : threads) {
        Post* lastSeenPost = nullptr; 
        
        for (const auto& c : t.getContents()) {
            if (Post* p = dynamic_cast<Post*>(c)) {
                lastSeenPost = p;
            } 
            else if (Reply* r = dynamic_cast<Reply*>(c)) {
                if (r->getReplyTo() == username) {
                    found = true;
                    cout << "---------------------------------------------------" << endl;
                    
                    if (lastSeenPost != nullptr) {
                        cout << "[Контекст обговорення в пості]: \"" << lastSeenPost->getTitle() 
                             << "\" (від " << lastSeenPost->getAuthor() << ")" << endl;
                    } else {
                        cout << "[Контекст обговорення]: (Гілка форуму)" << endl;
                    }
                    
                    r->printInfo(); 
                }
            }
        }
    }

    if (!found) {
        cout << "Користувачу " << username << " ще ніхто не відповідав на форумі." << endl;
    }
    cout << "===================================================" << endl;
}

void ForumEngine::printPostsAfterYear(int year) const {
    cout << "\n=== ПУБЛІКАЦІЇ СТВОРЕНІ ПІСЛЯ " << year << " РОКУ ===" << endl;
    for (const auto& t : threads) {
        for (const auto& c : t.getContents()) {
            if (c->getCreatedDate().year > year) {
                c->printInfo();
            }
        }
    }
}

void ForumEngine::printUserActivityHistory(const string& username) const {
    cout << "\n=== АУДІТ КОНТЕНТУ ПОРУШНИКА: " << username << " ===" << endl;
    bool hasActivity = false;
    for (const auto& t : threads) {
        for (const auto& c : t.getContents()) {
            if (c->getAuthor() == username) {
                c->printInfo(); 
                hasActivity = true;
            }
        }
    }
    if (!hasActivity) cout << "Користувач не має опублікованого контенту." << endl;
}
void ForumEngine::printUserCommentsWithPosts(const string& username) const {
    cout << "\n=== УСІ КОМЕНТАРІ КОРИСТУВАЧА: " << username << " ===" << endl;
    bool found = false;

    // Проходимо по всіх гілках форуму
    for (const auto& t : threads) {
        Post* lastSeenPost = nullptr; // Вказівник для збереження останнього посту в поточній гілці
        
        for (const auto& c : t.getContents()) {
            if (Post* p = dynamic_cast<Post*>(c)) {
                lastSeenPost = p;
            } 
            else if (Reply* r = dynamic_cast<Reply*>(c)) {
                if (r->getAuthor() == username) {
                    found = true;
                    cout << "---------------------------------------------------" << endl;

                    if (lastSeenPost != nullptr) {
                        cout << "[Пов'язаний пост]: \"" << lastSeenPost->getTitle() 
                             << "\" (від " << lastSeenPost->getAuthor() << ")" << endl;
                    } else {
                        cout << "[Пов'язаний пост]: (Самостійний коментар у гілці)" << endl;
                    }
                    
                    r->printInfo(); 
                }
            }
        }
    }

    if (!found) {
        cout << "Користувач ще не залишив жодного коментаря на форумі." << endl;
    }
    cout << "===================================================" << endl;
}
// --- ФАЙЛОВІ ОПЕРАЦІЇ ---

void ForumEngine::saveEngineData() const {
    ofstream uf(usersFile);
    if (uf.is_open()) {
        for (const auto& u : users) {
            uf << u.getID() << "," << u.getName() << "," << u.getEmail() << "," << u.getPassword() << "," << u.getDate().day << "," << u.getDate().month << "," << u.getDate().year << "," << u.getReputation() << "\n";
        }
        uf.close();
    }
    ofstream ff(forumFile);
    if (ff.is_open()) {
        for (const auto& t : threads) {
            ff << "T," << t.getName() << "\n";
            for (const auto& c : t.getContents()) ff << c->serialize(',') << "\n";
        }
        ff.close();
    }
    cout << "\n[Система]: Дані збережено!" << endl;
}
void ForumEngine::loadEngineData() {
    // Завантаження користувачів
    ifstream uf(usersFile);
    if (uf.is_open()) {
        users.clear(); string line;
        while (getline(uf, line)) {
            // Захист від порожніх рядків та невидимих символів (наприклад \r)
            if (line.empty() || line.length() < 5) continue; 
            
            stringstream ss(line);
            string sid, name, email, pass, sday, smonth, syear, srep;
            getline(ss, sid, ','); getline(ss, name, ','); getline(ss, email, ','); getline(ss, pass, ','); 
            getline(ss, sday, ','); getline(ss, smonth, ','); getline(ss, syear, ','); getline(ss, srep, ',');
            
            // Якщо важливе числове поле порожнє - ігноруємо цей битий рядок
            if(sid.empty() || sday.empty() || srep.empty()) continue;

            try {
                users.push_back(User(stol(sid), name, email, pass, Date(stoi(sday), stoi(smonth), stoi(syear)), stoi(srep)));
            } catch (...) {
                // Якщо stoi все ж спіймає сміття, програма не впаде, а просто пропустить користувача
            }
        }
        uf.close();
    }

    // Завантаження структури форуму
    ifstream ff(forumFile);
    if (ff.is_open()) {
        for(auto& t : threads) t.clearContents();
        threads.clear();
        string line; ForumThread* currentThread = nullptr;
        while (getline(ff, line)) {
            if (line.empty() || line.length() < 2) continue;
            
            stringstream ss(line);
            string marker; getline(ss, marker, ',');
            if (marker == "T") {
                string tName; getline(ss, tName);
                threads.push_back(ForumThread(tName));
                currentThread = &threads.back();
            } else if ((marker == "P" || marker == "R") && currentThread != nullptr) {
                string author, txt, sday, smonth, syear, srep;
                getline(ss, author, ','); getline(ss, txt, ','); getline(ss, sday, ','); 
                getline(ss, smonth, ','); getline(ss, syear, ','); getline(ss, srep, ',');
                
                if (sday.empty() || srep.empty()) continue; // Захист

                try {
                    Date d(stoi(sday), stoi(smonth), stoi(syear)); 
                    int rep = stoi(srep);
                    
                    if (marker == "P") {
                        string title, tag; getline(ss, title, ','); getline(ss, tag, ',');
                        currentThread->addContent(new Post(author, title, tag, txt, d, rep));
                    } else {
                        string replyTo; getline(ss, replyTo, ',');
                        currentThread->addContent(new Reply(author, txt, d, replyTo, rep));
                    }
                } catch (...) {
                    // Пропускаємо битий пост
                }
            }
        }
        ff.close();
    }
}