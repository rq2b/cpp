#include <iostream>
#include <string>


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

public:
    Unit(const std::string& name, int capacity) :
        name{ name },
        backpack{ capacity }
    {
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
    Map map{ 2 };

    Thing* a = new Thing{ "A" };
    Thing* b = new Thing{ "B" };
    Thing* c = new Thing{ "C" };

    map.addThing(a);
    map.addThing(b);
    if (!map.addThing(c)) {
      std::cout << "в карте недостаточно места\n";
    }

    Unit player{ "player", 1 };

    player.pickThing(&map, 0);
    player.pickThing(&map, 1);

    player.showBackpack();

    player.dropThing(&map, 0);

    map.show();

    delete a;
    delete b;
    delete c;

    return 0;
}

