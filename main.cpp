#include "ForumEngine.hpp"
#include <windows.h>
#include <cstdlib> 

int main() {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    ForumEngine engine;
    engine.loadEngineData(); 

    int choice;
    do {
        cout << "\n============= ГОЛОВНЕ МЕНЮ GOAT FORUM =============" << endl;
        cout << "[ БАЗОВІ ОПЕРАЦІЇ ]" << endl;
        cout << " 1. Перелік усіх зареєстрованих користувачів" << endl;
        cout << " 2. Реєстрація нового користувача" << endl;
        cout << " 3. Перегляд структури форуму (гілки та контент)" << endl;
        cout << " 4. Створити нову публікацію (Post/Reply)" << endl;
        cout << " 5. Оцінити контент (UpVote / DownVote)" << endl;
        cout << "\n[ АНАЛІТИКА ТА СТАТИСТИКА ]" << endl;
        cout << " 6. Список користувачів-боржників (репутація < 0)" << endl;
        cout << " 7. ТОП-3 найактивніших дописувачів (за кількістю постів)" << endl;
        cout << " 8. ТОП-5 найрейтинговіших публікацій форуму" << endl;
        cout << " 9. Визначити гілку з найбільшою кількістю повідомлень" << endl;
        cout << "\n[ БАГАТОФАКТОРНІ ФІЛЬТРИ ]" << endl;
        cout << "10. Повне аналітичне досьє на користувача" << endl;
        cout << "11. Пошук контенту за тегом" << endl;
        cout << "12. Знайти всі коментарі, написані у відповідь заданому користувачу" << endl;
        cout << "13. Отримати всі публікації, створені після заданого року" << endl;
        cout << "14. Вивести всі коментарі користувача із вказівкою пов'язаного посту" << endl;
        cout << "\n[ СИСТЕМНІ ]" << endl;
        cout << "99. Зберегти стан системи у текстові файли" << endl;
        cout << " 0. Вийти з програми" << endl;
        cout << "===================================================" << endl;
        cout << "Ваш вибір: ";
        
        while (!(cin >> choice)) {
            cout << "Помилка! Введіть число: ";
            cin.clear(); cin.ignore(123, '\n');
        }
        cin.ignore(); 

        switch (choice) {
            case 1: 
                engine.printUsersTable(); 
                break; 
                
            case 2: {
                long int id; string nickname, email, pass;
                cout << "Введіть унікальний ID числом: "; cin >> id; cin.ignore();
                cout << "Введіть нікнейм: "; getline(cin, nickname);
                cout << "Введіть ел. пошту: "; getline(cin, email);
                cout << "Введіть пароль: "; getline(cin, pass);
                
                bool success = engine.registerUser(User(id, nickname, email, pass, Date(22, 5, 2026), 0));
                
                if (success) {
                    cout << "\n[Успіх]: Користувача зареєстровано!" << endl;
                }
                break; 
            }
            case 3: {
                cout << "\nОберіть гілку для навігації:" << endl;
                for (size_t i = 0; i < engine.getThreads().size(); ++i) {
                    cout << i + 1 << ". " << engine.getThreads()[i].getName() << endl;
                }
                int tChoice; cin >> tChoice;
                if (tChoice > 0 && tChoice <= (int)engine.getThreads().size()) {
                    cout << "\n--- ГІЛКА: " << engine.getThreads()[tChoice - 1].getName() << " ---" << endl;
                    const auto& contents = engine.getThreads()[tChoice - 1].getContents();
                    if(contents.empty()) cout << "Гілка порожня." << endl;
                    for (const auto& c : contents) c->printInfo();
                } else {
                    cout << "Невірний вибір." << endl;
                }
                break;
            }
            case 4: {
                cout << "Введіть ваш нікнейм для перевірки авторства: ";
                string nick; getline(cin, nick);
                if (!engine.findUser(nick)) {
                    cout << "Помилка! Користувача не зареєстровано." << endl;
                    break;
                }
                cout << "Оберіть номер гілки:\n";
                for (size_t i = 0; i < engine.getThreads().size(); ++i) {
                    cout << i + 1 << ". " << engine.getThreads()[i].getName() << endl;
                }
                int tChoice; cin >> tChoice; cin.ignore();
                if (tChoice <= 0 || tChoice > (int)engine.getThreads().size()) break;
                
                cout << "1 - Створити новий Пост | 2 - Написати Відповідь: ";
                int postType; cin >> postType; cin.ignore();
                
                if (postType == 1) {
                    string title, tag, text;
                    cout << "Заголовок: "; getline(cin, title);
                    cout << "Тег (без #): "; getline(cin, tag);
                    cout << "Текст: "; getline(cin, text);
                    engine.getThreads()[tChoice - 1].addContent(new Post(nick, title, tag, text, Date(22, 5, 2026)));
                    cout << "[Успіх]: Пост додано." << endl;
                } else if (postType == 2) {
                    string targetUser, text;
                    cout << "Кому відповідаємо (нікнейм): "; getline(cin, targetUser);
                    cout << "Текст: "; getline(cin, text);
                    engine.getThreads()[tChoice - 1].addContent(new Reply(nick, text, Date(22, 5, 2026), targetUser));
                    cout << "[Успіх]: Відповідь додано." << endl;
                }
                break;
            }
            case 5: {
                cout << "Оберіть гілку:\n";
                for (size_t i = 0; i < engine.getThreads().size(); ++i) cout << i + 1 << ". " << engine.getThreads()[i].getName() << endl;
                int tChoice; cin >> tChoice;
                if (tChoice > 0 && tChoice <= (int)engine.getThreads().size()) {
                    auto& contents = engine.getThreads()[tChoice - 1].getContents();
                    if(contents.empty()) { cout << "Контент відсутній.\n"; break; }
                    cout << "Оберіть індекс елемента (0.." << contents.size()-1 << "): ";
                    size_t idx; cin >> idx;
                    if(idx < contents.size()) {
                        cout << "1 - UpVote (+1) | 2 - DownVote (-1): "; int vote; cin >> vote;
                        if(vote == 1) contents[idx]->upVote();
                        else if(vote == 2) contents[idx]->downVote();
                        cout << "[Подія]: Голос враховано!" << endl;
                    }
                }
                break;
            }
            case 6: engine.printDebtors(); break;
            case 7: engine.printTopActiveUsers(); break;
            case 8: engine.printTopRatedPosts(); break;
            case 9: engine.printMostActiveThread(); break;
            case 10: {
                cout << "Введіть нікнейм: "; string nick; getline(cin, nick);
                engine.analyzeUserProfile(nick); 
                break;
            }
            case 11: {
                cout << "Введіть тег: "; string tag; getline(cin, tag);
                engine.searchByTag(tag); 
                break;
            }
            case 12: {
                cout << "Введіть нікнейм користувача (кому відповідали): "; 
                string target; getline(cin, target);
                engine.printRepliesToUserWithPosts(target); 
                break;
            }
            case 13: {
                cout << "Введіть рік: "; int year; cin >> year;
                engine.printPostsAfterYear(year); 
                break;
            }
            case 14: {
                cout << "Введіть нікнейм користувача: "; string nick; getline(cin, nick);
                engine.printUserCommentsWithPosts(nick);
                break;
            }
            case 99: engine.saveEngineData(); break;
            case 0: cout << "Завершення роботи..." << endl; break;
            default: cout << "Невірний пункт меню." << endl; break;
        }

        if (choice != 0) {
            cout << "\n";
            system("pause"); // Чекає натискання клавіші
            system("cls");   // Очищає екран
        }

    } while (choice != 0);

    return 0;
}