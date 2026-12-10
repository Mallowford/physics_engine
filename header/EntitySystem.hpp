#pragma once
#include <vector>
#include <tuple>
#include <map>
#include <memory>
#include "./Components/Component.hpp"

class Entity {
    public:
        size_t id = 0;
        bool alive = true;
        std::vector<Component*> data;
        std::map<Component*, unsigned int> access;
    public:
        Entity();
        template <typename T, typename... TArgs> void add(TArgs&&... mArgs) {};
        template <typename T> T& get() {};
        template <typename T> bool has() {};
        template <typename T> void remove() {};
};

const unsigned int MAX_ENTITY_LIMIT = 1000;

class EntityManager {
    public:
        std::vector<std::unique_ptr<Entity>> list;
        unsigned int add_entity();
        unsigned int remove_entity(unsigned int id);
        // void add_component(unsigned int id, )
};