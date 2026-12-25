#include <iostream>
#include <string>

// Развить предыдущее ДЗ.
// Предусмотреть систему сражения юнитов. Можно рассмотреть пошаговую стратегию


class Thing
{
private:
    std::string name;

public:
    Thing(const std::string& name) :
        name{ name }
    {
    }

    std::string getName()
    {
        return this->name;
    }

    void show()
    {
        std::cout << this->name << '\n';
    }
};


class Backpack
{
private:
    Thing** things;
    int capacity;
    int count;

public:
    Backpack(int capacity) :
        things{ new Thing*[capacity] {} },
        capacity{ capacity },
        count{ 0 }
    {
    }

    ~Backpack()
    {
        delete[] this->things;
    }

    bool addThing(Thing* thing)
    {
        if (this->count >= this->capacity)
            return false;

        this->things[this->count++] = thing;
        return true;
    }

    Thing* getThing(int index)
    {
        if (index < 0 || index >= this->count)
            return nullptr;

        return this->things[index];
    }

    Thing* removeThing(int index)
    {
        if (index < 0 || index >= this->count)
            return nullptr;

        Thing* thing = this->things[index];

        for (int i = index; i < this->count - 1; ++i)
            this->things[i] = this->things[i + 1];

        this->things[--this->count] = nullptr;

        return thing;
    }

    void show()
    {
        for (int i = 0; i < this->count; ++i)
            this->things[i]->show();
    }
};


class Map
{
private:
    Thing** things;
    int capacity;
    int count;

public:
    Map(int capacity) :
        things{ new Thing*[capacity] {} },
        capacity{ capacity },
        count{ 0 }
    {
    }

    ~Map()
    {
        delete[] this->things;
    }

    bool addThing(Thing* thing)
    {
        if (this->count >= this->capacity)
            return false;

        this->things[this->count++] = thing;
        return true;
    }

    Thing* getThing(int index)
    {
        if (index < 0 || index >= this->count)
            return nullptr;

        return this->things[index];
    }

    Thing* removeThing(int index)
    {
        if (index < 0 || index >= this->count)
            return nullptr;

        Thing* thing = this->things[index];

        for (int i = index; i < this->count - 1; ++i)
            this->things[i] = this->things[i + 1];

        this->things[--this->count] = nullptr;

        return thing;
    }

    void show()
    {
        for (int i = 0; i < this->count; ++i)
            this->things[i]->show();
    }
};


class Unit
{
private:
    std::string name;
    Backpack backpack;

    int health;
    int attack;
    int defense;
    int damage;

    bool unlimitedRetaliation;

public:
    Unit(
        const std::string& name,
        int capacity,
        int health,
        int attack,
        int defense,
        int damage,
        bool unlimitedRetaliation
    ) :
        name{ name },
        backpack{ capacity },
        health{ health },
        attack{ attack },
        defense{ defense },
        damage{ damage },
        unlimitedRetaliation{ unlimitedRetaliation }
    {
    }

    bool isAlive() const
    {
        return this->health > 0;
    }

    void showStats()
    {
        std::cout << this->name << '\n';
        std::cout << "Health: " << this->health << '\n';
        std::cout << "Attack: " << this->attack << '\n';
        std::cout << "Defense: " << this->defense << '\n';
        std::cout << "Damage: " << this->damage << '\n';
    }

    void takeDamage(int damage)
    {
        if (!this->isAlive())
            return;

        this->health -= damage;

        if (this->health < 0)
            this->health = 0;

        std::cout << this->name << " takes " << damage << " damage; health: " << this->health << '\n';

        if (!this->isAlive())
            std::cout << this->name << " is defeated\n";
    }

    void attackUnit(Unit* target)
    {
        if (!this->isAlive() || target == nullptr)
            return;

        if (!target->isAlive())
            return;

        int damage = this->damage + this->attack - target->defense;

        if (damage < 1)
            damage = 1;

        std::cout << this->name << " attacks " << target->name << '\n';

        target->takeDamage(damage);

        if (target->isAlive() && target->unlimitedRetaliation)
        {
            std::cout << target->name << " retaliates\n";

            target->attackUnit(this);
        }
    }

    bool pickThing(Map* map, int index)
    {
        Thing* thing = map->getThing(index);

        if (thing == nullptr)
            return false;

        if (!this->backpack.addThing(thing))
            return false;

        map->removeThing(index);

        return true;
    }

    bool dropThing(Map* map, int index)
    {
        Thing* thing = this->backpack.getThing(index);

        if (thing == nullptr)
            return false;

        if (!map->addThing(thing))
            return false;

        this->backpack.removeThing(index);

        return true;
    }

    void showBackpack()
    {
        this->backpack.show();
    }
};


int main()
{
    Unit griffin{"Griffin", 5, 25, 6, 6, 5, true};
    Unit titan{"Titan", 5, 300, 24, 24, 50, false};
    
    griffin.showStats();
    titan.showStats();

    griffin.attackUnit(&titan);
    titan.attackUnit(&griffin);
    griffin.attackUnit(&titan);

    griffin.showStats();
    titan.showStats();

    return 0;
}

