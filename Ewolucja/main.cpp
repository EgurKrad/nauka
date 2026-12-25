#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <map>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <vector>

class World;
class Animal;
class Plant;

struct Position {
    int x;
    int y;

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

enum PriorityIndex {
    PRIORITY_EMPTY = 0,
    PRIORITY_PLANT,
    PRIORITY_SAME_WEAKER,
    PRIORITY_SAME_STRONGER,
    PRIORITY_OTHER_WEAKER,
    PRIORITY_OTHER_STRONGER,
    PRIORITY_REPRODUCE,
    PRIORITY_COUNT
};

static int clampInt(int value, int low, int high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static std::string oneDecimal(double value) {
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "%.1f", value);
    return buffer;
}

//static void makeReproductionPriorityHighest(std::array<double, PRIORITY_COUNT>& priorities) {
//    double highestOther = 0.0;
//    for (int i = 0; i < PRIORITY_COUNT; ++i) {
//        if (i != PRIORITY_REPRODUCE) {
//            highestOther = std::max(highestOther, priorities[i]);
//        }
//    }
//
//    priorities[PRIORITY_REPRODUCE] =
//        std::max(priorities[PRIORITY_REPRODUCE], highestOther + 1.0);
//}

class Organism {
public:
    int id;
    int age;
    double strength;
    double startStrength;
    int maxAge;
    double strengthForReproduction;
    Position pos;
    bool alive;

    Organism(Position p, double start, int maxAgeValue, double reproductionStrength)
        : id(nextId++),
          age(0),
          strength(start),
          startStrength(start),
          maxAge(maxAgeValue),
          strengthForReproduction(reproductionStrength),
          pos(p),
          alive(true) {}

    virtual ~Organism() {}

    virtual void takeTurn(World& world) = 0;
    virtual const char* speciesName() const = 0;
    virtual char symbol() const = 0;
    virtual COLORREF color() const = 0;
    virtual bool isAnimal() const { return false; }
    virtual bool isPlant() const { return false; }

    bool ageOneTurn() {
        age += 1;
        if (age > maxAge) {
            alive = false;
            return false;
        }
        return true;
    }

private:
    static int nextId;
};

int Organism::nextId = 1;

class Plant : public Organism {
public:
    Plant(Position p, double start, int maxAgeValue, double reproductionStrength)
        : Organism(p, start, maxAgeValue, reproductionStrength) {}

    bool isPlant() const override { return true; }
    void takeTurn(World& world) override;
    virtual std::unique_ptr<Plant> makeChild(Position p) const = 0;
};

class Grass : public Plant {
public:
    explicit Grass(Position p) : Plant(p, 1.0, 10, 3.0) {}

    const char* speciesName() const override { return "Grass"; }
    char symbol() const override { return 'G'; }
    COLORREF color() const override { return RGB(71, 164, 80); }
    std::unique_ptr<Plant> makeChild(Position p) const override {
        return std::unique_ptr<Plant>(new Grass(p));
    }
};

class Berry : public Plant {
public:
    explicit Berry(Position p) : Plant(p, 2.0, 15, 5.0) {}  

    const char* speciesName() const override { return "Berry"; }
    char symbol() const override { return 'B'; }
    COLORREF color() const override { return RGB(180, 60, 180); }
    std::unique_ptr<Plant> makeChild(Position p) const override {
        return std::unique_ptr<Plant>(new Berry(p));
    }
};

class Animal : public Organism {
public:
    std::array<double, PRIORITY_COUNT> priorities;

    Animal(Position p,
           double start,
           int maxAgeValue,
           double reproductionStrength,
           const std::array<double, PRIORITY_COUNT>& priorityValues)
        : Organism(p, start, maxAgeValue, reproductionStrength),
          priorities(priorityValues) {
//        makeReproductionPriorityHighest(priorities);
    }

    bool isAnimal() const override { return true; }
    void takeTurn(World& world) override;
    virtual std::unique_ptr<Animal> makeChild(
        Position p,
        const std::array<double, PRIORITY_COUNT>& childPriorities) const = 0;
    virtual bool isHerbivore() const { return false; }
    virtual bool isCarnivore() const { return false; }

protected:
    PriorityIndex classifyNeighbor(World& world, Position target) const;
    bool tryReproduce(World& world);
    void moveTo(World& world, Position target);
};

class Herbivore : public Animal {
public:
    Herbivore(Position p,
              double start,
              int maxAgeValue,
              double reproductionStrength,
              const std::array<double, PRIORITY_COUNT>& priorityValues)
        : Animal(p, start, maxAgeValue, reproductionStrength, priorityValues) {}

    bool isHerbivore() const override { return true; }
};

class Sheep : public Herbivore {
public:
    Sheep(Position p, const std::array<double, PRIORITY_COUNT>& priorityValues)
        : Herbivore(p, 4.0, 20, 6.0, priorityValues) {}

    const char* speciesName() const override { return "Sheep"; }
    char symbol() const override { return 'S'; }
    COLORREF color() const override { return RGB(245, 245, 235); }
    std::unique_ptr<Animal> makeChild(
        Position p,
        const std::array<double, PRIORITY_COUNT>& childPriorities) const override {
        return std::unique_ptr<Animal>(new Sheep(p, childPriorities));
    }
};

class Carnivore : public Animal {
public:
    Carnivore(Position p,
              double start,
              int maxAgeValue,
              double reproductionStrength,
              const std::array<double, PRIORITY_COUNT>& priorityValues)
        : Animal(p, start, maxAgeValue, reproductionStrength, priorityValues) {}

    bool isCarnivore() const override { return true; }
};

class Wolf : public Carnivore {
public:
    Wolf(Position p, const std::array<double, PRIORITY_COUNT>& priorityValues)
        : Carnivore(p, 50.0, 100, 60.0, priorityValues) {}

    const char* speciesName() const override { return "Wolf"; }
    char symbol() const override { return 'W'; }
    COLORREF color() const override { return RGB(105, 112, 120); }
    std::unique_ptr<Animal> makeChild(
        Position p,
        const std::array<double, PRIORITY_COUNT>& childPriorities) const override {
        return std::unique_ptr<Animal>(new Wolf(p, childPriorities));
    }
};

class Bear : public Carnivore {
public:
    Bear(Position p, const std::array<double, PRIORITY_COUNT>& priorityValues)
        : Carnivore(p, 50.0, 100, 80.0, priorityValues) {}

    const char* speciesName() const override { return "Bear"; }
    char symbol() const override { return 'B'; }
    COLORREF color() const override { return RGB(126, 82, 47); }
    std::unique_ptr<Animal> makeChild(
        Position p,
        const std::array<double, PRIORITY_COUNT>& childPriorities) const override {
        return std::unique_ptr<Animal>(new Bear(p, childPriorities));
    }
};

class World {
public:
    static const int SIZE = 50;

    int turn;
    std::vector<std::unique_ptr<Organism> > organisms;
    std::mt19937 rng;

    World() : turn(0), rng(static_cast<unsigned int>(std::time(nullptr))) {
        reset();
    }

    void reset() {
        organisms.clear();
        turn = 0;
        seedWorld();
    }

    void step() {
        turn += 1;

        std::vector<Organism*> current;
        for (size_t i = 0; i < organisms.size(); ++i) {
            if (organisms[i]->alive) {
                current.push_back(organisms[i].get());
            }
        }

        std::shuffle(current.begin(), current.end(), rng);
        for (size_t i = 0; i < current.size(); ++i) {
            if (current[i]->alive) {
                current[i]->takeTurn(*this);
            }
        }

        cleanupDead();
    }

    bool inBounds(Position p) const {
        return p.x >= 0 && p.x < SIZE && p.y >= 0 && p.y < SIZE;
    }

    std::vector<Position> neighbors(Position p) const {
        std::vector<Position> result;
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                if (dx == 0 && dy == 0) continue;
                Position n = {p.x + dx, p.y + dy};
                if (inBounds(n)) {
                    result.push_back(n);
                }
            }
        }
        return result;
    }

    template <typename T>
    void add(std::unique_ptr<T> organism) {
        organisms.push_back(std::unique_ptr<Organism>(organism.release()));
    }

    Plant* plantAt(Position p) const {
        for (size_t i = 0; i < organisms.size(); ++i) {
            Organism* organism = organisms[i].get();
            if (organism->alive && organism->isPlant() && organism->pos == p) {
                return static_cast<Plant*>(organism);
            }
        }
        return nullptr;
    }

    std::vector<Animal*> animalsAt(Position p, const Animal* except = nullptr) const {
        std::vector<Animal*> result;
        for (size_t i = 0; i < organisms.size(); ++i) {
            Organism* organism = organisms[i].get();
            if (!organism->alive || !organism->isAnimal() || !(organism->pos == p)) {
                continue;
            }
            Animal* animal = static_cast<Animal*>(organism);
            if (except != nullptr && animal == except) {
                continue;
            }
            result.push_back(animal);
        }
        return result;
    }

    Animal* strongestAnimalAt(Position p, const Animal* except = nullptr) const {
        std::vector<Animal*> animals = animalsAt(p, except);
        if (animals.empty()) {
            return nullptr;
        }

        Animal* strongest = animals[0];
        for (size_t i = 1; i < animals.size(); ++i) {
            if (animals[i]->strength > strongest->strength) {
                strongest = animals[i];
            }
        }
        return strongest;
    }

    bool completelyEmpty(Position p) const {
        if (plantAt(p) != nullptr) {
            return false;
        }
        return animalsAt(p).empty();
    }

    Position randomFrom(const std::vector<Position>& positions) {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(positions.size()) - 1);
        return positions[dist(rng)];
    }

    std::vector<Position> emptyNeighborCells(Position p) const {
        std::vector<Position> result;
        std::vector<Position> nearby = neighbors(p);
        for (size_t i = 0; i < nearby.size(); ++i) {
            if (completelyEmpty(nearby[i])) {
                result.push_back(nearby[i]);
            }
        }
        return result;
    }

    std::vector<Animal*> sameSpeciesNeighbors(const Animal& animal) const {
        std::vector<Animal*> result;
        std::vector<Position> nearby = neighbors(animal.pos);
        for (size_t i = 0; i < nearby.size(); ++i) {
            std::vector<Animal*> animals = animalsAt(nearby[i]);
            for (size_t j = 0; j < animals.size(); ++j) {
                if (std::string(animals[j]->speciesName()) == animal.speciesName() &&
                    animals[j]->strength >= animals[j]->strengthForReproduction) {
                    result.push_back(animals[j]);
                }
            }
        }
        return result;
    }

    int countPlants() const {
        int count = 0;
        for (size_t i = 0; i < organisms.size(); ++i) {
            if (organisms[i]->alive && organisms[i]->isPlant()) count += 1;
        }
        return count;
    }

    int countAnimals() const {
        int count = 0;
        for (size_t i = 0; i < organisms.size(); ++i) {
            if (organisms[i]->alive && organisms[i]->isAnimal()) count += 1;
        }
        return count;
    }

    std::vector<Animal*> livingAnimals() const {
        std::vector<Animal*> result;
        for (size_t i = 0; i < organisms.size(); ++i) {
            if (organisms[i]->alive && organisms[i]->isAnimal()) {
                result.push_back(static_cast<Animal*>(organisms[i].get()));
            }
        }
        std::sort(result.begin(), result.end(), [](Animal* a, Animal* b) {
            return a->id < b->id;
        });
        return result;
    }

private:
    void cleanupDead() {
        organisms.erase(
            std::remove_if(
                organisms.begin(),
                organisms.end(),
                [](const std::unique_ptr<Organism>& organism) {
                    return !organism->alive;
                }),
            organisms.end());
    }
// Do zmiany priorytetów------------------------------------------------------------
    std::array<double, PRIORITY_COUNT> randomPriorities() {
        std::uniform_real_distribution<double> priorityValue(0.0, 8.0);
//        std::uniform_real_distribution<double> reproductionBonus(1.0, 3.0);
        std::array<double, PRIORITY_COUNT> result;
        for (int i = 0; i < PRIORITY_COUNT; ++i) {
            result[i] = priorityValue(rng);
        }
		
		result[PRIORITY_REPRODUCE] = 10.0;
		result[PRIORITY_OTHER_STRONGER] = 0.0;
		
        return result;
    }

    Position randomEmptyCell() {
        std::vector<Position> empty;
        for (int y = 0; y < SIZE; ++y) {
            for (int x = 0; x < SIZE; ++x) {
                Position p = {x, y};
                if (completelyEmpty(p)) {
                    empty.push_back(p);
                }
            }
        }
        return randomFrom(empty);
    }

// Początkowa populacja --------------------------------------------------------------------------
    void seedWorld() {
        for (int i = 0; i < 455; ++i) {
            add(std::unique_ptr<Plant>(new Grass(randomEmptyCell())));
        }
        for (int i = 0; i < 800; ++i) {
            add(std::unique_ptr<Animal>(
                new Sheep(randomEmptyCell(), randomPriorities())));
        }
        for (int i = 0; i < 200; ++i) {
            add(std::unique_ptr<Animal>(
                new Wolf(randomEmptyCell(), randomPriorities())));
        }
        for (int i = 0; i < 100; ++i) {
            add(std::unique_ptr<Animal>(
                new Bear(randomEmptyCell(), randomPriorities())));
        }
        for (int i = 0; i < 200; ++i) {
    		add(std::unique_ptr<Plant>(new Berry(randomEmptyCell())));
		}
    }
};

void Plant::takeTurn(World& world) {
    if (!ageOneTurn()) {
        return;
    }

    strength += 1.0;
    if (strength >= strengthForReproduction) {
        std::vector<Position> empty = world.emptyNeighborCells(pos);
        if (!empty.empty()) {
            world.add(makeChild(world.randomFrom(empty)));
        }
    }
}

PriorityIndex Animal::classifyNeighbor(World& world, Position target) const {
    Animal* animal = world.strongestAnimalAt(target, this);
    if (animal != nullptr) {
        bool sameSpecies = std::string(animal->speciesName()) == speciesName();
        bool weaker = animal->strength < strength;
        if (sameSpecies && weaker) return PRIORITY_SAME_WEAKER;
        if (sameSpecies) return PRIORITY_SAME_STRONGER;
        if (weaker) return PRIORITY_OTHER_WEAKER;
        return PRIORITY_OTHER_STRONGER;
    }

    if (world.plantAt(target) != nullptr) {
        return PRIORITY_PLANT;
    }

    return PRIORITY_EMPTY;
}

bool Animal::tryReproduce(World& world) {
    std::vector<Position> nearby = world.neighbors(pos);
    double bestNeighborPriority = -1.0;
    for (size_t i = 0; i < nearby.size(); ++i) {
        PriorityIndex category = classifyNeighbor(world, nearby[i]);
        bestNeighborPriority = std::max(bestNeighborPriority, priorities[category]);
    }

    if (priorities[PRIORITY_REPRODUCE] < bestNeighborPriority) {
        return false;
    }
    
    if (strength < strengthForReproduction) {
        return false;
    }

    std::vector<Animal*> allPartners = world.sameSpeciesNeighbors(*this);
    std::vector<Animal*> validPartners;
    for (size_t i = 0; i < allPartners.size(); ++i) {
        if (allPartners[i]->strength >= allPartners[i]->strengthForReproduction) {
            validPartners.push_back(allPartners[i]);
        }
    }

    
    if (validPartners.empty()) {
        return false;
    }

    std::vector<Position> empty = world.emptyNeighborCells(pos);
    if (empty.empty()) {
        return false;
    }

    Animal* partner = validPartners[0];
    for (size_t i = 1; i < validPartners.size(); ++i) {
        if (validPartners[i]->strength > partner->strength) {
            partner = validPartners[i];
        }
    }
    
   // oryginalny, losowy wybór     
//    Animal* partner = validPartners[std::uniform_int_distribution<int>(
//        0, static_cast<int>(validPartners.size()) - 1)(world.rng)];

    std::array<double, PRIORITY_COUNT> childPriorities;
    for (int i = 0; i < PRIORITY_COUNT; ++i) {
        childPriorities[i] = (priorities[i] + partner->priorities[i]) / 2.0;
    }

    double cost = startStrength / 2.0;
    strength -= cost;
    partner->strength -= cost;
    // ta część nie powinna nigdy działać
//    if (strength <= 0.0) {
//        alive = false;
//    }
//    if (partner->strength <= 0.0) {
//        partner->alive = false;
//    }

    world.add(makeChild(world.randomFrom(empty), childPriorities));
    return true;
}

void Animal::moveTo(World& world, Position target) {
    Animal* defender = world.strongestAnimalAt(target, this);
    if (defender != nullptr) {
        bool attackerWins = false;
        if (strength > defender->strength) {
            attackerWins = true;
        } else if (strength == defender->strength) {
            if (isCarnivore() && defender->isHerbivore()) {
                attackerWins = true;
            } else if (isHerbivore() && defender->isCarnivore()) {
                attackerWins = false;
            } else {
                attackerWins = std::uniform_int_distribution<int>(0, 1)(world.rng) == 1;
            }
        }

        if (attackerWins) {
            double defeatedStrength = defender->strength;
            defender->alive = false;
            if (isCarnivore()) {
                strength += defeatedStrength;
            }
            pos = target;
        } else {
            double defeatedStrength = strength;
            alive = false;
            if (defender->isCarnivore()) {
                defender->strength += defeatedStrength;
            }
        }
        return;
    }

    Plant* plant = world.plantAt(target);
    if (plant != nullptr && isHerbivore()) {
        strength += plant->strength;
        plant->alive = false;
    }

    pos = target;
}

void Animal::takeTurn(World& world) {
    if (!ageOneTurn()) {
        return;
    }

    strength -= 1.0;
    if (strength <= 0.0) {
        alive = false;
        return;
    }

    if (tryReproduce(world)) {
        return;
    }

    std::vector<Position> nearby = world.neighbors(pos);
    if (nearby.empty()) {
        return;
    }

    double bestPriority = -1.0;
    std::vector<Position> bestTargets;
    for (size_t i = 0; i < nearby.size(); ++i) {
        PriorityIndex category = classifyNeighbor(world, nearby[i]);
        double value = priorities[category];
        if (value > bestPriority + 0.0001) {
            bestPriority = value;
            bestTargets.clear();
            bestTargets.push_back(nearby[i]);
        } else if (std::fabs(value - bestPriority) < 0.0001) {
            bestTargets.push_back(nearby[i]);
        }
    }

    if (!bestTargets.empty()) {
        moveTo(world, world.randomFrom(bestTargets));
    }
}

// Od tego momentu zaczyna się część wygenerowana przez ChatGPT - frontend
static World gWorld;
static bool gAutoRun = false;
static int gScroll = 0;
static HWND gButtonStep = nullptr;
static HWND gButtonAuto = nullptr;
static HWND gButtonReset = nullptr;

static const int ID_STEP = 101;
static const int ID_AUTO = 102;
static const int ID_RESET = 103;
static const int ID_TIMER = 201;

static void drawText(HDC hdc, int x, int y, const std::string& text, COLORREF color) {
    SetTextColor(hdc, color);
    SetBkMode(hdc, TRANSPARENT);
    TextOutA(hdc, x, y, text.c_str(), static_cast<int>(text.size()));
}

static void fillRectColor(HDC hdc, RECT rect, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(hdc, &rect, brush);
    DeleteObject(brush);
}

static void drawButtonLikeHeader(HDC hdc, RECT rect, const std::string& text) {
    fillRectColor(hdc, rect, RGB(239, 242, 245));
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(196, 202, 208));
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
    drawText(hdc, rect.left + 10, rect.top + 7, text, RGB(29, 36, 43));
}

static void drawOrganismToken(HDC hdc, int x, int y, int size, Organism* organism) {
    COLORREF outline = RGB(40, 45, 50);
    HBRUSH brush = CreateSolidBrush(organism->color());
    HPEN pen = CreatePen(PS_SOLID, 1, outline);
    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    Ellipse(hdc, x, y, x + size, y + size);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);

    char label[2] = {organism->symbol(), '\0'};
    SIZE textSize;
    GetTextExtentPoint32A(hdc, label, 1, &textSize);
    drawText(
        hdc,
        x + (size - textSize.cx) / 2,
        y + (size - textSize.cy) / 2,
        label,
        RGB(20, 24, 27));
}

static void drawBoard(HDC hdc, RECT client) {
    int left = 18;
    int top = 72;
    int availableW = client.right - client.left - 500;
    int availableH = client.bottom - client.top - 96;
    int cell = std::max(18, std::min(availableW / World::SIZE, availableH / World::SIZE));
    int boardSize = cell * World::SIZE;

    RECT boardBg = {left - 1, top - 1, left + boardSize + 1, top + boardSize + 1};
    fillRectColor(hdc, boardBg, RGB(48, 55, 61));

    for (int y = 0; y < World::SIZE; ++y) {
        for (int x = 0; x < World::SIZE; ++x) {
            RECT cellRect = {
                left + x * cell,
                top + y * cell,
                left + (x + 1) * cell,
                top + (y + 1) * cell
            };
            COLORREF base = ((x + y) % 2 == 0) ? RGB(229, 235, 220) : RGB(216, 227, 207);
            fillRectColor(hdc, cellRect, base);

            Position p = {x, y};
            Plant* plant = gWorld.plantAt(p);
            std::vector<Animal*> animals = gWorld.animalsAt(p);

            if (plant != nullptr) {
                RECT grassRect = {
                    cellRect.left + 3,
                    cellRect.top + 3,
                    cellRect.left + cell / 2,
                    cellRect.top + cell / 2
                };
                fillRectColor(hdc, grassRect, plant->color());
            }

            if (!animals.empty()) {
                Animal* animal = animals[0];
                for (size_t i = 1; i < animals.size(); ++i) {
                    if (animals[i]->strength > animal->strength) {
                        animal = animals[i];
                    }
                }
                int token = std::max(12, cell - 8);
                drawOrganismToken(
                    hdc,
                    cellRect.left + (cell - token) / 2,
                    cellRect.top + (cell - token) / 2,
                    token,
                    animal);
            } else if (plant != nullptr && cell >= 24) {
                char label[2] = {plant->symbol(), '\0'};
                drawText(hdc, cellRect.left + cell - 15, cellRect.top + cell - 18, label, RGB(24, 80, 32));
            }
        }
    }

    HPEN gridPen = CreatePen(PS_SOLID, 1, RGB(185, 195, 181));
    HGDIOBJ oldPen = SelectObject(hdc, gridPen);
    for (int i = 0; i <= World::SIZE; ++i) {
        MoveToEx(hdc, left + i * cell, top, nullptr);
        LineTo(hdc, left + i * cell, top + boardSize);
        MoveToEx(hdc, left, top + i * cell, nullptr);
        LineTo(hdc, left + boardSize, top + i * cell);
    }
    SelectObject(hdc, oldPen);
    DeleteObject(gridPen);

    std::ostringstream caption;
    caption << "World 30 x 30";
    drawText(hdc, left, top + boardSize + 12, caption.str(), RGB(67, 74, 80));
}

static void drawSidebar(HDC hdc, RECT client) {
    int left = std::max(638, static_cast<int>(client.right) - 470);
    int top = 72;
    int width = client.right - left - 18;
    int bottom = client.bottom - 20;

    RECT panel = {left, top, left + width, bottom};
    fillRectColor(hdc, panel, RGB(250, 251, 252));

    std::ostringstream stats;
    stats << "Turn " << gWorld.turn
          << "   plants: " << gWorld.countPlants()
          << "   animals: " << gWorld.countAnimals();
    drawButtonLikeHeader(hdc, {left, top, left + width, top + 36}, stats.str());

    std::vector<Animal*> animals = gWorld.livingAnimals();
    std::ostringstream hint;
    hint << "Priorities (" << animals.size() << ")";
    drawText(hdc, left + 10, top + 48, hint.str(), RGB(37, 43, 49));

    RECT listRect = {left + 4, top + 72, left + width - 4, bottom - 4};
    HRGN clip = CreateRectRgn(listRect.left, listRect.top, listRect.right, listRect.bottom);
    SelectClipRgn(hdc, clip);

    int y = listRect.top - gScroll;
    for (size_t i = 0; i < animals.size(); ++i) {
        Animal* animal = animals[i];
        RECT item = {listRect.left + 2, y, listRect.right - 2, y + 58};
        if (item.bottom >= listRect.top && item.top <= listRect.bottom) {
            COLORREF bg = (i % 2 == 0) ? RGB(244, 247, 249) : RGB(235, 240, 243);
            fillRectColor(hdc, item, bg);

            std::ostringstream line1;
            line1 << "#" << animal->id << " " << animal->speciesName()
                  << "  pos=(" << animal->pos.x << "," << animal->pos.y << ")"
                  << "  str=" << oneDecimal(animal->strength)
                  << "  age=" << animal->age << "/" << animal->maxAge;
            drawText(hdc, item.left + 8, item.top + 6, line1.str(), RGB(28, 35, 42));

            std::ostringstream line2;
            line2 << "e " << oneDecimal(animal->priorities[PRIORITY_EMPTY])
                  << "  p " << oneDecimal(animal->priorities[PRIORITY_PLANT])
                  << "  sw " << oneDecimal(animal->priorities[PRIORITY_SAME_WEAKER])
                  << "  ss " << oneDecimal(animal->priorities[PRIORITY_SAME_STRONGER]);
            drawText(hdc, item.left + 8, item.top + 25, line2.str(), RGB(70, 77, 84));

            std::ostringstream line3;
            line3 << "ow " << oneDecimal(animal->priorities[PRIORITY_OTHER_WEAKER])
                  << "  os " << oneDecimal(animal->priorities[PRIORITY_OTHER_STRONGER])
                  << "  rep " << oneDecimal(animal->priorities[PRIORITY_REPRODUCE]);
            drawText(hdc, item.left + 8, item.top + 42, line3.str(), RGB(70, 77, 84));
        }
        y += 62;
    }

    SelectClipRgn(hdc, nullptr);
    DeleteObject(clip);
}

static void drawHeader(HDC hdc, RECT client) {
    RECT background = {0, 0, client.right, 58};
    fillRectColor(hdc, background, RGB(34, 42, 50));

    HFONT font = CreateFontA(
        25, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HGDIOBJ oldFont = SelectObject(hdc, font);
    drawText(hdc, 18, 16, "Evolution simulation", RGB(255, 255, 255));
    SelectObject(hdc, oldFont);
    DeleteObject(font);

    drawText(hdc, 448, 21, "S Sheep   W Wolf   B Bear", RGB(214, 223, 230));
}

static void paintWindow(HWND hwnd, HDC hdc) {
    RECT client;
    GetClientRect(hwnd, &client);

    HDC memoryDc = CreateCompatibleDC(hdc);
    HBITMAP bitmap = CreateCompatibleBitmap(hdc, client.right, client.bottom);
    HGDIOBJ oldBitmap = SelectObject(memoryDc, bitmap);

    fillRectColor(memoryDc, client, RGB(228, 233, 237));

    HFONT font = CreateFontA(
        15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HGDIOBJ oldFont = SelectObject(memoryDc, font);

    drawHeader(memoryDc, client);
    drawBoard(memoryDc, client);
    drawSidebar(memoryDc, client);

    SelectObject(memoryDc, oldFont);
    DeleteObject(font);

    BitBlt(hdc, 0, 0, client.right, client.bottom, memoryDc, 0, 0, SRCCOPY);
    SelectObject(memoryDc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memoryDc);
}

static void stepSimulation(HWND hwnd) {
    gWorld.step();
    int maxScroll = std::max(0, static_cast<int>(gWorld.livingAnimals().size()) * 62 - 520);
    gScroll = clampInt(gScroll, 0, maxScroll);
    InvalidateRect(hwnd, nullptr, FALSE);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        gButtonStep = CreateWindowA(
            "BUTTON", "Next turn",
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            18, 626, 132, 34,
            hwnd, reinterpret_cast<HMENU>(ID_STEP), GetModuleHandle(nullptr), nullptr);
        gButtonAuto = CreateWindowA(
            "BUTTON", "Auto",
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            158, 626, 92, 34,
            hwnd, reinterpret_cast<HMENU>(ID_AUTO), GetModuleHandle(nullptr), nullptr);
        gButtonReset = CreateWindowA(
            "BUTTON", "Reset",
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            258, 626, 92, 34,
            hwnd, reinterpret_cast<HMENU>(ID_RESET), GetModuleHandle(nullptr), nullptr);
        SetTimer(hwnd, ID_TIMER, 350, nullptr);
        return 0;

    case WM_SIZE:
        if (gButtonStep != nullptr) {
            RECT client;
            GetClientRect(hwnd, &client);
            int buttonY = std::max(626, static_cast<int>(client.bottom) - 52);
            MoveWindow(gButtonStep, 18, buttonY, 132, 34, TRUE);
            MoveWindow(gButtonAuto, 158, buttonY, 92, 34, TRUE);
            MoveWindow(gButtonReset, 258, buttonY, 92, 34, TRUE);
        }
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_STEP:
            stepSimulation(hwnd);
            return 0;
        case ID_AUTO:
            gAutoRun = !gAutoRun;
            SetWindowTextA(gButtonAuto, gAutoRun ? "Pause" : "Auto");
            return 0;
        case ID_RESET:
            gWorld.reset();
            gScroll = 0;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        break;

    case WM_TIMER:
        if (wParam == ID_TIMER && gAutoRun) {
            stepSimulation(hwnd);
            return 0;
        }
        break;

    case WM_MOUSEWHEEL: {
        int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        int maxScroll = std::max(0, static_cast<int>(gWorld.livingAnimals().size()) * 62 - 520);
        gScroll = clampInt(gScroll - delta / 2, 0, maxScroll);
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        paintWindow(hwnd, hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        KillTimer(hwnd, ID_TIMER);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, message, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int showCommand) {
    const char* className = "WorldSimulationWindow";

    WNDCLASSA windowClass = {};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = className;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    RegisterClassA(&windowClass);

    HWND hwnd = CreateWindowExA(
        0,
        className,
        "Evolution simulation in C++",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        1120,
        760,
        nullptr,
        nullptr,
        instance,
        nullptr);

    if (hwnd == nullptr) {
        return 0;
    }

    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);

    MSG message = {};
    while (GetMessageA(&message, nullptr, 0, 0)) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }

    return 0;
}
