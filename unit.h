#ifndef UNIT_H
#define UNIT_H

#include"terrain.h"

class coor {
    public :
    int x , y ;
    coor(int = 0 ,int = 0 ) ;
    const coor & operator = (const coor &) ; 
    const void display() ;
//    const coor & operator - (const coor &) ;
//   const coor & operator + (const coor &) ;
} ;

enum UnitType { SETTLER , WARRIOR , WORKER , NO_UNIT } ;

class Unit {
    protected :
    coor position ;
    coor home ;
    bool moved = false ;
    void wander(const World& map , int leash) ;

    public :
    Unit(int = 0 , int = 0 ) ;
    virtual ~Unit() {}
    virtual UnitType type() const = 0 ;
    virtual int maintenance() const = 0 ;
    virtual void move(const World& map) = 0 ;
    virtual bool wantsToSettle() const ;
    int x() const ;
    int y() const ;
    bool step(int dx , int dy , const World& map) ;
    bool hasMoved() const ;
    void markMoved() ;
    virtual void resetMove() ;
} ;

class settler : public Unit {
    private :
    int steps = 0 ;
    bool ready = false ;

    public :
    settler(int = 0  , int = 0 ) ; // Settler initial coordinates : coordinates of the main city
    UnitType type() const ;
    int maintenance() const ;
    void move(const World& map) ;
    bool wantsToSettle() const ;
    
    // Assumption : settles in a single move  
} ;

class Fighter {
    protected :
    int health ;

    public :
    Fighter() ;
    int getHealth() const ;
    int getMaxHealth() const ;
} ;

class warrior : public Unit , public Fighter {
    public :
    warrior(int = 0 , int = 0 ) ;
    UnitType type() const ;
    int maintenance() const ;
    void move(const World& map) ;
    coor w_move(int,int) ;  // Since warrrior can only move to a valid coordinate , therefor no default value 
    bool combat(warrior& defender) ;
    void resetMove() ;
} ;

class pop : public Unit {
    public :
    pop(int = 0 , int = 0 ) ;
    UnitType type() const ;
    int maintenance() const ;
    void move(const World& map) ;
} ;

Unit* createUnit(UnitType t , int x , int y) ;
int unitBaseCost(UnitType t) ;
const char* unitName(UnitType t) ;

#endif
