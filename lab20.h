#include<iostream>
#include<string>
#include<ctime>
#include<cstdlib>
#include<vector>
#include<iomanip>

using namespace std;

class Equipment{
    int hpmax;
    int atk;
    int def;
    public:
        Equipment(int h, int a, int d){
            hpmax = h; atk = a; def = d;
        }
        vector<int> getStat(){
            vector<int> stat;
            stat.push_back(hpmax);
            stat.push_back(atk);
            stat.push_back(def);
            return stat;
        }          
};

class Unit{
        string name;
        string type;        
        int hp;
        int hpmax;
        int atk;
        int def;
        bool guard_on;
        bool dodge_on; 
        Equipment *equipment; 
    public:         
        Unit(string,string); 
        void showStatus();
        void newTurn();
        int attack(Unit &);
        int ultimateAttack(Unit &); 
        int beAttacked(int);
        int heal(); 
        void guard();
        void dodge(); 
        bool isDead();
        void equip(Equipment *);  
};

Unit::Unit(string t,string n){ 
    type = t;
    name = n;
    if(type == "Hero"){
        hpmax = rand()%20+120;
        atk = rand()%5+14;
        def = rand()%3+9;
    }else if(t == "Monster"){
        hpmax = rand()%20+250;
        atk = rand()%5+25;
        def = rand()%3+5;
    }
    hp = hpmax; 
    guard_on = false;
    dodge_on = false; // [เงื่อนไข] เริ่มต้นสถานะหลบหลีกเป็น false
    equipment = NULL;
}

void Unit::showStatus(){
    if(type == "Hero"){
        cout << "---------------------------------------\n"; 
        cout << name << "\n"; 
        cout << "HP: " << hp << "/" << hpmax << "\tATK: "<< atk << "\t\tDEF: "<< def;       
        cout << "\n---------------------------------------\n";
    }   
    else if(type == "Monster"){
        cout << "\t\t\t\t---------------------------------------\n"; 
        cout << "\t\t\t\t" << name << "\n"; 
        cout << "\t\t\t\tHP: " << hp << "\t\tATK: "<< atk << "\t\tDEF: "<< def;
        cout << "\n\t\t\t\t---------------------------------------\n";
    }
}

void Unit::newTurn(){
    guard_on = false; 
    dodge_on = false; // [เงื่อนไข] Reset สถานะหลบหลีกทุกครั้งที่เริ่ม Turn ใหม่
}

void Unit::dodge(){
    dodge_on = true; // [เงื่อนไข] เปิดใช้งานสถานะหลบหลีก
}

int Unit::beAttacked(int oppatk){
    int dmg;
    if(oppatk > def){
        dmg = oppatk - def;
        if(guard_on) dmg = dmg/3;
        
        // [เงื่อนไข] กลไกการหลบหลีก
        if(dodge_on){
            if(rand()%2 == 0){ 
                dmg = 0; // หลบสำเร็จ: ความเสียหายเป็น 0
            }else{
                dmg = dmg * 2; // หลบพลาด: ความเสียหายเป็น 2 เท่า
            }
        }
    }else{
        dmg = 0; // กรณีพลังโจมตีน้อยกว่าพลังป้องกัน
    }
    
    hp -= dmg;
    if(hp <= 0) hp = 0;
    return dmg; 
}

int Unit::attack(Unit &opp){
    return opp.beAttacked(atk);
}

int Unit::ultimateAttack(Unit &opp){
    return opp.beAttacked(atk * 2); // กลไกการโจมตีด้วยท่าไม้ตาย
}

int Unit::heal(){
    int h = rand()%21 + 10;
    if(hp + h > hpmax) h = hpmax - hp;
    hp = hp + h;
    return h;
}

void Unit::guard(){
    guard_on = true;
}   

bool Unit::isDead(){
    return (hp <= 0);
}

void Unit::equip(Equipment *new_eq){
    if(equipment != NULL){
        vector<int> old_stat = equipment->getStat();
        hpmax -= old_stat[0];
        atk -= old_stat[1];
        def -= old_stat[2];
    }
    equipment = new_eq;
    vector<int> new_stat = equipment->getStat();
    hpmax += new_stat[0];
    atk += new_stat[1];
    def += new_stat[2];
    if(hp > hpmax) hp = hpmax;
}