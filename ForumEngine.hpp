#ifndef FORUM_ENGINE_H
#define FORUM_ENGINE_H

#include "models.hpp"

class ForumEngine {
private:
    vector<User> users;
    vector<ForumThread> threads;
    const string usersFile = "users.txt";
    const string forumFile = "forum_data.txt";

public:
    ForumEngine();
    
    // Базові операції
    bool registerUser(const User& u); 
    User* findUser(const string& name);
    vector<ForumThread>& getThreads();
    void printUsersTable() const;
    
    // Файлові операції
    void saveEngineData() const;
    void loadEngineData();
    
    // Аналітичні запити та фільтри
    void printTopThreads() const;
    void printDebtors() const;
    void searchByTag(const string& targetTag) const;
    void analyzeUserProfile(const string& username) const;
    void printTopActiveUsers() const;
    void printTopRatedPosts() const;
    void printMostActiveThread() const;
    void printPostsAfterYear(int year) const;
    void printUserActivityHistory(const string& username) const;
    void printUserCommentsWithPosts(const string& username) const;
    void printRepliesToUserWithPosts(const string& username) const;
};

#endif