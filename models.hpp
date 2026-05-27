#ifndef MODELS_H
#define MODELS_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

struct Date {
    int day; int month; int year;
    Date(int d = 1, int m = 1, int y = 1970) : day(d), month(m), year(y) {}
    friend ostream& operator<<(ostream& os, const Date& d) {
        os << setfill('0') << setw(2) << d.day << "."
           << setfill('0') << setw(2) << d.month << "." << d.year;
        return os;
    }
};

class ReputationSystem {
protected:
    int reputation;
public:
    ReputationSystem(int r = 0) : reputation(r) {}
    virtual void upVote() { reputation++; }
    virtual void downVote() { reputation--; }
    int getReputation() const { return reputation; }
};

class User : public ReputationSystem {
private:
    long int id;
    string username, email, password;
    Date registrationDate;
    static int userCount;
public:
    // Базовий клас ReputationSystem ініціалізується першим, далі поля за порядком
    User(long int id = 0, string name = "Unknown", string email = "Unknown", string parol = "Unknown", Date date = Date(), int rating = 0)
        : ReputationSystem(rating), id(id), username(name), email(email), password(parol), registrationDate(date) { userCount++; }
    
    User(const User& other) 
        : ReputationSystem(other.reputation), id(other.id), username(other.username), email(other.email), password(other.password), registrationDate(other.registrationDate) { userCount++; }
    
    ~User() { userCount--; }

    long int getID() const { return id; }
    string getName() const { return username; }
    string getEmail() const { return email; }
    string getPassword() const { return password; }
    Date getDate() const { return registrationDate; }
    static int getUserCount() { return userCount; }

    void printProfile() const {
        cout << "ID: " << id << " | Нікнейм: " << username << " | Репутація: " << reputation << " | Реєстрація: " << registrationDate << endl;
    }
};

class Content : public ReputationSystem {
protected:
    string authorName, text;
    Date createdDate;
public:
    // Знову ж таки: спочатку базовий клас, потім змінні
    Content(string author = "Unknown", string txt = "Unknown", Date d = Date(), int rep = 0) 
        : ReputationSystem(rep), authorName(author), text(txt), createdDate(d) {}
    
    virtual ~Content() {}
    string getAuthor() const { return authorName; }
    string getText() const { return text; }
    Date getCreatedDate() const { return createdDate; }
    
    virtual void printInfo() const = 0;
    virtual string serialize(char typeIdentifier) const {
        stringstream ss;
        ss << typeIdentifier << "," << authorName << "," << text << "," << createdDate.day << "," << createdDate.month << "," << createdDate.year << "," << reputation;
        return ss.str();
    }
};

class Post : public Content {
private:
    string title, tag;
public:
    Post(string author="Unknown", string tlt="Unknown", string tg="None", string txt="Unknown", Date d=Date(), int rep=0) 
        : Content(author, txt, d, rep), title(tlt), tag(tg) {}
    
    string getTitle() const { return title; }
    string getTag() const { return tag; }

   void printInfo() const override {
        cout << "\n[ПОСТ] " << title << " (#" << tag << ") | Автор: " << authorName 
             << " | Дата: " << createdDate // <--- Додали вивід дати
             << " | Рейтинг: " << reputation 
             << "\nТекст: " << text << "\n" 
             << setfill('-') << setw(50) << "" << setfill(' ') << endl;
    }
    string serialize(char /* typeIdentifier */) const override {
        stringstream ss; ss << Content::serialize('P') << "," << title << "," << tag; return ss.str();
    }
};

class Reply : public Content {
private:
    string replyToUser;
public:
    Reply(string author="Unknown", string txt="Unknown", Date d=Date(), string toUser="Unknown", int rep=0) 
        : Content(author, txt, d, rep), replyToUser(toUser) {}
        
    string getReplyTo() const { return replyToUser; }
    
    void printInfo() const override {
        cout << "  -> [ВІДПОВІДЬ] для " << replyToUser << " від " << authorName 
             << " | Дата: " << createdDate // <--- Додали вивід дати
             << " | Рейтинг: " << reputation 
             << "\n     Текст: " << text << "\n" 
             << setfill('-') << setw(50) << "" << setfill(' ') << endl;
    }
    string serialize(char /* typeIdentifier */) const override {
        stringstream ss; ss << Content::serialize('R') << "," << replyToUser; return ss.str();
    }
};

class ForumThread {
private:
    string threadName;
    vector<Content*> contents;
public:
    ForumThread(string name = "Unknown") : threadName(name) {}
    
    ForumThread(ForumThread&& other) noexcept 
        : threadName(move(other.threadName)), contents(move(other.contents)) {
        other.contents.clear(); 
    }
    // Забороняємо небезпечне копіювання
    ForumThread(const ForumThread&) = delete; 
    ForumThread& operator=(const ForumThread&) = delete;
    
    ~ForumThread() { for (auto c : contents) delete c; contents.clear(); }
    
    string getName() const { return threadName; }
    const vector<Content*>& getContents() const { return contents; }
    void addContent(Content* c) { contents.push_back(c); }
    void clearContents() { for (auto c : contents) delete c; contents.clear(); }
};

#endif