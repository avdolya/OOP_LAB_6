#pragma once
#include <string>

class Observer {
    public:
        virtual ~Observer() = default;
        virtual void onFight(const std::string& event) = 0;
};


class ConsoleObserver : public Observer {
    public:
        void onFight(const std::string& event) override;
};


class FileObserver : public Observer {
    private:
        std::string filename;
    public:
        FileObserver(const std::string& filename = "log.txt");
        void onFight(const std::string& event) override;
};