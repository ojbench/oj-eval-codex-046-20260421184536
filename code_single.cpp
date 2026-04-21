#include <bits/stdc++.h>
using namespace std;

namespace final{
    class Fighter;
    class Protector;
    class Caster;

    class Base{
        friend class Fighter;
        friend class Protector;
        friend class Caster;
    private:
        std::string name;
        int health, attack;
        bool alive, defensive;
        inline static int aliveNumber = 0;
    protected:
        Base(const std::string& name, const int health, const int attack)
            : name(name), health(health), attack(attack), alive(true), defensive(false) {
            ++aliveNumber;
        }
    public:
        virtual ~Base(){
            if (alive) --aliveNumber;
        }
        static int getAliveNumber(){ return aliveNumber; }
        virtual void launch_attack(Base* target) = 0;
        virtual void defend(bool flag) = 0;
        bool isAlive(){ return alive; }
        bool isDefensive(){ return defensive; }
    };

    class Fighter:public Base{
    public:
        Fighter (const std::string& name, const int health,const int attack):Base(name,health,attack){}
        void launch_attack(Base* target);
        void defend(bool flag){
            if (flag) { defensive = 1; health += 3; attack += 2; }
            else { defensive = 0; }
        }
    };

    class Protector:public Base{
    public:
        Protector (const std::string& name, const int health,const int attack):Base(name,health,attack){}
        void launch_attack(Base* target);
        void defend(bool flag){
            if (flag) { defensive = 1; health += 7; attack += 1; }
            else { defensive = 0; }
        }
    };

    class Caster:public Base{
    public:
        Caster (const std::string& name, const int health,const int attack):Base(name,health,attack){}
        void launch_attack(Base* target);
        void defend(bool flag){
            if (flag) { defensive = 1; health += 5; }
            else { defensive = 0; }
        }
    };

    inline int typeEffectMultiplierForFighter(const Base* target){
        return dynamic_cast<const Caster*>(target) ? 2 : 1;
    }
    inline int typeEffectMultiplierForProtector(const Base* target){
        return dynamic_cast<const Fighter*>(target) ? 2 : 1;
    }
    inline int typeEffectMultiplierForCaster(const Base* target){
        return dynamic_cast<const Protector*>(target) ? 2 : 1;
    }

    inline const char* roleName(const Base* p){
        if (dynamic_cast<const Fighter*>(p)) return "Fighter";
        if (dynamic_cast<const Protector*>(p)) return "Protector";
        if (dynamic_cast<const Caster*>(p)) return "Caster";
        return "Unknown";
    }

    void Fighter::launch_attack(Base *target) {
        int mult = typeEffectMultiplierForFighter(target);
        int damage = attack * mult;
        if (target->defensive){
            int net = damage - target->attack;
            if (net > 0) target->health -= net;
            health -= target->attack; // Fighter takes reflect
        } else {
            target->health -= damage;
        }
        bool target_dead_now = target->health <= 0 && target->alive;
        bool self_dead_now = health <= 0 && alive;
        if (target_dead_now){
            target->alive = false; --Base::aliveNumber;
            std::cout << roleName(target) << ' ' << target->name << " is killed\n";
        }
        if (self_dead_now){
            alive = false; --Base::aliveNumber;
            std::cout << roleName(this) << ' ' << name << " is killed\n";
        }
    }

    void Protector::launch_attack(Base *target) {
        int mult = typeEffectMultiplierForProtector(target);
        int damage = attack * mult;
        if (target->defensive){
            int net = damage - target->attack;
            if (net > 0) target->health -= net;
            health -= target->attack; // Protector takes reflect
        } else {
            target->health -= damage;
        }
        bool target_dead_now = target->health <= 0 && target->alive;
        bool self_dead_now = health <= 0 && alive;
        if (target_dead_now){
            target->alive = false; --Base::aliveNumber;
            std::cout << roleName(target) << ' ' << target->name << " is killed\n";
        }
        if (self_dead_now){
            alive = false; --Base::aliveNumber;
            std::cout << roleName(this) << ' ' << name << " is killed\n";
        }
    }

    void Caster::launch_attack(Base *target) {
        int mult = typeEffectMultiplierForCaster(target);
        int damage = attack * mult;
        if (target->defensive){
            int net = damage - target->attack;
            if (net > 0) target->health -= net;
            // Caster does not take reflect
        } else {
            target->health -= damage;
        }
        bool target_dead_now = target->health <= 0 && target->alive;
        bool self_dead_now = health <= 0 && alive;
        if (target_dead_now){
            target->alive = false; --Base::aliveNumber;
            std::cout << roleName(target) << ' ' << target->name << " is killed\n";
        }
        if (self_dead_now){
            alive = false; --Base::aliveNumber;
            std::cout << roleName(this) << ' ' << name << " is killed\n";
        }
    }
}

using final::Base;
using final::Fighter;
using final::Protector;
using final::Caster;

Base* baseptrArray[1005];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, h, att, round=0, cnt=0;
    string roleInput, nameInput;
    if(!(cin>>n)) return 0;
    for(int i=0;i<n;++i){
        cin >> roleInput >> nameInput >> h >> att;
        if(roleInput=="Fighter") baseptrArray[i]= new Fighter(nameInput,h,att);
        if(roleInput=="Protector") baseptrArray[i]= new Protector(nameInput,h,att);
        if(roleInput=="Caster") baseptrArray[i]= new Caster(nameInput,h,att);
    }
    while(final::Base::getAliveNumber() > 1){
        ++round;
        for(int i=0;i<n;++i){
            Base* &ptr = baseptrArray[i];
            if(ptr->isAlive()){
                ++cnt;
                if(cnt==7){ ptr->defend(true); cnt=0; }
                else ptr->defend(false);
            }
        }
        for(int i=0;i<n;++i){
            Base* &ptr = baseptrArray[i];
            if(ptr->isAlive() && !ptr->isDefensive()){
                for(int j=0;j<n;++j){
                    if(j!=i && baseptrArray[j]->isAlive()){
                        ptr->launch_attack(baseptrArray[j]);
                        break;
                    }
                }
            }
        }
    }
    cout << round << '\n';
    for(int i=0;i<n;++i) delete baseptrArray[i];
    return 0;
}

