#pragma once
#include <iostream>
#include <string>
#include <cmath>

enum class NPCType { PRINCESS, DRAGON, KNIGHT };

class Point {
    private:
        int x;
        int y;
    public:
        Point();
        Point(int x, int y);
        void setter_x(int x);
        void setter_y(int y);
        int getter_x() const;
        int getter_y() const;

        double distance_to(const Point& other) const;
};
class NPC {
    protected:
        Point position;
        NPCType type;
        bool alive;
        std::string name;
    public:
        NPC(const Point& pos, NPCType type, const std::string& name);
        virtual ~NPC() = default;

        virtual Point get_position() const;
        NPCType get_type() const;
        std::string get_name() const;
        bool is_alive() const;
        

        void kill();
        void change_position(const Point& new_pos);
        double distance_to(const NPC& other) const;
        virtual void accept(class Visitor& visitor) = 0;
    
};