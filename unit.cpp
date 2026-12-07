#include"unit.h"
#include"util.h"
#include<iostream>
#include<cstdlib>
#include<algorithm>
using namespace std ;

const int S_COST = 20 ;
const int W_COST = 20 ;
const int P_COST = 15 ;
const int S_MAINTENANCE = 1 ;
const int W_MAINTENANCE = 2 ;
const int P_MAINTENANCE = 1 ;
const int SETTLE_STEPS = 3 ;
const int MIN_SETTLE_FOOD = 4 ;
const int WARRIOR_LEASH = 2 ;
const int POP_LEASH = 1 ;
const int MAX_HEALTH = 10 ;
const int COMBAT_DAMAGE = 3 ;
const int HEAL_PER_TURN = 2 ;

static int chebyshev(int x1 , int y1 , int x2 , int y2) {
    return max(abs(x1 - x2) , abs(y1 - y2)) ;
}

static int areaFood(const World& map , int cx , int cy) {
    int total = 0 ;
    for(int dy = -1 ; dy <= 1 ; dy++)
    for(int dx = -1 ; dx <= 1 ; dx++)
    if(map.inBounds(cx + dx , cy + dy))
    total += map.at(cx + dx , cy + dy).productivity.crop ;
    return total ;
}

coor::coor(int a , int b) {
    x = a ; y = b ; 
}

// overloading assignment operator 
const coor & coor::operator = (const coor &other ) {
    x = other.x ;
    y = other.y ;
    return *this ;
}

 const void coor::display(){
    cout << "x = " << x << "y = "<< y << endl ; 
 }

Unit::Unit(int a , int b) : position(a , b) , home(a , b) {}

bool Unit::wantsToSettle() const {
    return false ;
}

int Unit::x() const {
    return position.x ;
}

int Unit::y() const {
    return position.y ;
}

bool Unit::step(int dx , int dy , const World& map) {
    int nx = position.x + dx ;
    int ny = position.y + dy ;
    if(moved || (dx == 0 && dy == 0) || abs(dx) > 1 || abs(dy) > 1) return false ;
    if(!map.inBounds(nx , ny)) return false ;
    position.x = nx ;
    position.y = ny ;
    moved = true ;
    return true ;
}

bool Unit::hasMoved() const {
    return moved ;
}

void Unit::resetMove() {
    moved = false ;
}

void Unit::markMoved() {
    moved = true ;
}

void Unit::wander(const World& map , int leash) {
    int nx = position.x + rand() % 3 - 1 ;
    int ny = position.y + rand() % 3 - 1 ;
    if(map.inBounds(nx , ny) && chebyshev(home.x , home.y , nx , ny) <= leash)
    {
        position.x = nx ;
        position.y = ny ;
    }
}

// Settlers edge cases are not currently included
// each settler per 9 tiles 

settler::settler(int a,int b) : Unit(a , b) {}

UnitType settler::type() const {
    return SETTLER ;
}

int settler::maintenance() const {
    return S_MAINTENANCE ;
}

void settler::move(const World& map) {
    int bestFood = -1 ;
    int bx = position.x ;
    int by = position.y ;
    int current = chebyshev(home.x , home.y , position.x , position.y) ;

    for(int dy = -1 ; dy <= 1 ; dy++)
    {
        for(int dx = -1 ; dx <= 1 ; dx++)
        {
            int nx = position.x + dx ;
            int ny = position.y + dy ;
            if((dx == 0 && dy == 0) || !map.inBounds(nx , ny)) continue ;
            if(chebyshev(home.x , home.y , nx , ny) <= current) continue ;
            int food = areaFood(map , nx , ny) ;
            if(food > bestFood)
            {
                bestFood = food ;
                bx = nx ;
                by = ny ;
            }
        }
    }

    if(bestFood >= 0)
    {
        position.x = bx ;
        position.y = by ;
        steps++ ;
        ready = steps >= SETTLE_STEPS && bestFood >= MIN_SETTLE_FOOD ;
    }
    else
    {
        home = position ;
    }
}

bool settler::wantsToSettle() const {
    return ready ;
}

warrior::warrior(int a, int b) : Unit(a , b) {}

UnitType warrior::type() const {
    return WARRIOR ;
}

int warrior::maintenance() const {
    return W_MAINTENANCE ;
}

void warrior::move(const World& map) {
    wander(map , WARRIOR_LEASH) ;
}

coor warrior::w_move(int a , int b) {
    //if no warrior already present at the coordinate,
    // move without using combat() function

    position.x = a ; 
    position.y = b ; 
    return position ;
}

bool warrior::combat(warrior& defender) {
    while(health > 0 && defender.health > 0)
    {
        int attackRoll = rand() % 6 + 1 ;
        int defenceRoll = rand() % 6 + 1 ;
        if(attackRoll > defenceRoll) defender.health -= COMBAT_DAMAGE ;
        else health -= COMBAT_DAMAGE ;
    }
    return health > 0 ;
}

Fighter::Fighter() {
    health = MAX_HEALTH ;
}

int Fighter::getHealth() const {
    return health ;
}

int Fighter::getMaxHealth() const {
    return MAX_HEALTH ;
}

void warrior::resetMove() {
    Unit::resetMove() ;
    health = clampTo(health + HEAL_PER_TURN , 0 , MAX_HEALTH) ;
}

pop::pop(int a , int b) : Unit(a , b) {}

UnitType pop::type() const {
    return WORKER ;
}

int pop::maintenance() const {
    return P_MAINTENANCE ;
}

void pop::move(const World& map) {
    wander(map , POP_LEASH) ;
}

Unit* createUnit(UnitType t , int x , int y) {
    if(t == NO_UNIT) return NULL ;
    if(t == SETTLER) return new settler(x , y) ;
    if(t == WARRIOR) return new warrior(x , y) ;
    return new pop(x , y) ;
}

int unitBaseCost(UnitType t) {
    if(t == SETTLER) return S_COST ;
    if(t == WARRIOR) return W_COST ;
    return P_COST ;
}

const char* unitName(UnitType t) {
    if(t == SETTLER) return "Settler" ;
    if(t == WARRIOR) return "Warrior" ;
    if(t == WORKER) return "Worker" ;
    return "Idle" ;
}
