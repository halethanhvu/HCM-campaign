/*
 * Ho Chi Minh City University of Technology
 * Faculty of Computer Science and Engineering
 * Initial code for Assignment 2
 * Programming Fundamentals Spring 2025
 * Date: 02.02.2025
 */

// The library here is concretely set, students are not allowed to include any other libraries.
#ifndef _H_HCM_CAMPAIGN_H_
#define _H_HCM_CAMPAIGN_H_

#include "main.h"

////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
/// Complete the following functions
/// DO NOT modify any parameters in the functions.
////////////////////////////////////////////////////////////////////////

// Forward declaration
class Unit;
class UnitList;
class Army;
class TerrainElement;

class Vehicle;
class Infantry;

class LiberationArmy;
class ARVN;

class Position;

class Road;
class Mountain;
class River;
class Urban;
class Fortification;
class SpecialZone;

class BattleField;

class HCMCampaign;
class Configuration;

enum VehicleType
{
    TRUCK,
    MORTAR,
    ANTIAIRCRAFT,
    ARMOREDCAR,
    APC,
    ARTILLERY,
    TANK
};
enum InfantryType
{
    SNIPER,
    ANTIAIRCRAFTSQUAD,
    MORTARSQUAD,
    ENGINEER,
    SPECIALFORCES,
    REGULARINFANTRY
};

class Army
{
protected:
    int LF, EXP;
    string name;
    UnitList *unitList;
    BattleField *battleField;

public:
    Army(const Unit** unitArray, int size, string name, BattleField*
    battleField);
    Army(Unit **unitArray, int size, string name, BattleField *battleField);
    UnitList* getUnitList() const { return unitList; }
    int getEXP();
    void setEXP(int EXP);
    int getLF();
    void setLF(int LF);
    void recalculate_LF_EXP(int weight_rate = 1, int quantity_rate = 1);
    void removeWeakUnits();
    virtual void fight(Army *enemy, bool defense = false) = 0;
    virtual string str() const = 0;
};

class Position
{
private:
    int r, c;

public:
    Position(int r = 0, int c = 0);
    Position(const string &str_pos); // Example: str_pos = "(1,15)"
    int getRow() const;
    int getCol() const;
    void setRow(int r);
    void setCol(int c);
    string str() const; // Example: returns "(1,15)"
};

class Unit
{
friend class Army;
friend class LiberationArmy;
friend class ARVN;
protected:
    int quantity, weight;
    Position pos;
public:
    Unit(int quantity, int weight, Position pos);
    virtual int getAttackScore() = 0;
    Position getCurrentPosition() const;
    virtual string str() const = 0;
};

class Vehicle : public Unit
{
private:
    VehicleType vehicleType;
public:
    Vehicle(int quantity, int weight, const Position pos, VehicleType vehicleType);
    int getAttackScore();
    VehicleType getVehicleType() const;
    int getQuantity() const;
    void addQuantity(int amount);
    string str() const; 
};

class Infantry : public Unit{
private:
    InfantryType infantryType;
public:
    Infantry(int quantity, int weight, const Position pos, InfantryType infantryType);
    int getAttackScore();
    InfantryType getInfantryType() const;
    int getQuantity() const;
    void addQuantity(int amount);
    string str() const;

};

class LiberationArmy : public Army{

public:
    LiberationArmy(const Unit** unitArray, int size, string name,
    BattleField* battleField);
    LiberationArmy(Unit** unitArray, int size, string name,
        BattleField* battleField);
    void fight (Army* enemy, bool defense = false);
    string str() const;
};

class ARVN : public Army{
public:
    ARVN(const Unit** unitArray, int size, string name, BattleField*
    battleField);
    ARVN(Unit** unitArray, int size, string name, 
        BattleField* battleField);
    void fight(Army* enemy, bool defense = false);
    string str() const;
};

struct Node{
    Unit* unit;
    Node* next;
    Node(Unit* unit);
};

class UnitList
{
private:
    Node* head;
    Node* tail;
    int capacity;
    int size;
    
    // TODO
public:
    UnitList(int LF, int EXP);
    ~UnitList();
    Node* getHead();
    void addNodeToHead(Unit* unit);
    void addNodeToTail(Unit* unit);
    bool isSpecialNumber(int num, int base);
    bool insert(Unit *unit);                   // return true if insert successfully
    bool isContain(VehicleType vehicleType);   // return true if it exists
    bool isContain(InfantryType infantryType); // return true if it exists
    void deleteUnitAt(int index);
    void removeWeakUnits();
    int getSize();
    string str() const;
    // TODO
};

class TerrainElement
{
protected:
    Position pos;
public:
    TerrainElement(Position pos);
    ~TerrainElement();
    virtual void getEffect(Army *army) = 0;
    Position getPosition() const;
};

class Road : public TerrainElement
{
public:
    Road(Position pos);
    void getEffect(Army *army)override;
};

class Mountain : public TerrainElement
{
public:
    Mountain(Position pos);
    void getEffect(Army *army)override;
};

class River : public TerrainElement
{
public:
    River(Position pos);
    void getEffect(Army *army)override;
};

class Urban : public TerrainElement
{
public:
    Urban(Position pos);
    void getEffect(Army *army)override;
};

class Fortification : public TerrainElement
{
public:
    Fortification(Position pos);
    void getEffect(Army *army)override;
};

class SpecialZone : public TerrainElement
{
public:
    SpecialZone(Position pos);
    void getEffect(Army *army)override;
};

class BattleField
{
private:
    int n_rows, n_cols;
    // TODO
    TerrainElement*** map; // Map 2D lưu con trỏ địa hình
public:
    BattleField(int n_rows, int n_cols, vector<Position *> arrayForest,
                vector<Position *> arrayRiver, vector<Position *> arrayFortification,
                vector<Position *> arrayUrban, vector<Position *> arraySpecialZone);
    ~BattleField();
    void setTerrainElement(Position pos, TerrainElement* element);
    TerrainElement* getTerrainElementAt(Position pos) const;
    
    void applyEffect(Army* army);
    string str() const;
};

class Configuration
{
private:
    int n_rows, n_cols;
    vector<Position*> arrayForest, arrayRiver, arrayFortification, 
    arrayUrban, arraySpecialZone;
    Unit** liberationUnits;
    Unit** ARVNUnits;
    int numLiberationUnits;
    int numARVNUnits;
    int eventCode;
public:
    Configuration(const string & filepath);
    ~Configuration();
    void PositionArray(const string& line, vector<Position*> &arr);
    void UnitArr(const string& line);
    int getRow()const;
    int getCol()const;
    vector<Position*> getForest() const;
    vector<Position*> getRiver() const;
    vector<Position*> getFortification() const;
    vector<Position*> getUrban() const;
    vector<Position*> getSpecialZone() const;
    Unit** getLiberationUnits() const;
    int getNumLiberationUnits() const;
    Unit** getARVNUnits() const;
    int getNumARVNUnits() const;
    int getEventCode() const;
    string str() const;
};

class HCMCampaign
{
private:
    Configuration *config;
    BattleField *battleField;
    LiberationArmy *liberationArmy;
    ARVN *arvn;

    void handleEvent(const int &code); // Xử lý mã sự kiện

public:
    HCMCampaign(const string &config_file_path);
    ~HCMCampaign();
    void run();
    string printResult()const;
};

#endif