// GeekBrains_13.5.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>

//          Фасад
//
class HealthComponent {
public:
    void GetDamage()
    {
        std::cout << "Player get damage\n" <<
            "Complex calculations based on health, "<<
            "buffs, resistances and armor" << std::endl;
    }

    void Dead()
    {
        std::cout << "Player is dead\n" <<
            "Turn off VFx, kill summons, start" <<
            "animations, drop items, change score" << std::endl;
    }
};
class WeaponComponent {
public:
    void AttackMelee() { 
        std::cout << "Player attacks with melee weapon\n" <<
            "Start animation, spawn VFx" << std::endl;
    }

    void AttackRange()
    {
        std::cout << "Player attacks with range weapon\n" <<
            "Check distance, barriers, ammo, spawn bullets" <<
            ", start animations, spawn VFx" << std::endl;
    }
};

// сам фасад
class Character {
private:
    HealthComponent Health;
    WeaponComponent Weapon;
    bool bHasRangeWeapon = true;
public:
    void GetAttack()
    {
        std::cout << "\nPlayer was attacked" << std::endl;
        if (true) {// проверка попадания по игроку
            Health.GetDamage();
        }
    }

    void Attack()
    {
       std::cout << "\nPlayer try attacks" << std::endl;
       if(bHasRangeWeapon) {
           Weapon.AttackRange();
           bHasRangeWeapon = false;//оружие одноразовое 
       }
       else {
           Weapon.AttackMelee();
       }
    }
};
void FasadDemonstration() {
    Character Player;
    Player.GetAttack();
    Player.Attack();
    Player.Attack();
}

//          Заместитель
//
class Mesh {
public:
    virtual void display() = 0;
};

class RealMesh : public Mesh {
private:
    std::string MeshName;

public:
    RealMesh(const std::string& meshName) : MeshName(meshName) {
        std::cout << "Loading mesh: " << MeshName << std::endl;
    }

    void display() override {
        std::cout << "Displaying mesh: " << MeshName << std::endl;
    }
};

class MeshProxy : public Mesh {
private:
    RealMesh* Mesh;
    std::string MeshName;

public:
    MeshProxy(const std::string& meshName) : MeshName(meshName), Mesh(nullptr) {}

    void display() override {
        // The Proxy checks if the Real Object is created and loads it if necessary
        if (Mesh == nullptr) {
            Mesh = new RealMesh(MeshName);
        }
        Mesh->display();
    }
};
void ProxyDemonstration() {
    // Create a proxy
    Mesh* CharacterMesh = new MeshProxy("TheBigFatPanda.fbx");

    // Display the mesh
    CharacterMesh->display();

    // Displaying the mesh again (the Proxy won't reload it)
    CharacterMesh->display();

    delete CharacterMesh; // Clean up
}

//          Компоновщик
//
class PageObject {
public:
    virtual void Add(PageObject a) {}
    virtual void Remove() {}
    virtual void Delete(PageObject a) {}
};

class Page : public PageObject {
public:
    void Add(PageObject a)
    {
        std::cout << "something is added to the page" << std::endl;
    }
    void Remove()
    {
        std::cout << "something is removed from the page"
            << std::endl;
    }
    void Delete(PageObject a)
    {
        std::cout << "something is deleted from page " << std::endl;
    }
};

class Copy : public PageObject {
    std::vector<PageObject> copyPages;

public:
    void AddElement(PageObject a)
    {
        copyPages.push_back(a);
    }

    void Add(PageObject a)
    {
        std::cout << "something is added to the copy" << std::endl;
    }
    void Remove()
    {
        std::cout << "something is removed from the copy"
            << std::endl;
    }
    void Delete(PageObject a)
    {
        std::cout << "something is deleted from the copy";
    }
};
void CompositeDemonstration() {
    Page PageA;
    Page PageB;
    Copy allcopy;
    allcopy.AddElement(PageA);
    allcopy.AddElement(PageB);

    allcopy.Add(PageA);
    PageA.Add(PageB);

    allcopy.Remove();
    PageB.Remove();
}

//          Адаптер
// 
// Legacy enemy class (Adaptee)
class LegacyEnemy {
public:
    void CastSpecialAttack(const std::string& text)
    {
        std::cout << "Enemy attack: " << text << " with power (" 
            << Power <<")" << std::endl;
    }
private:
    int Power = 999;
};

// Modern enemy (Client)
class ModernEnemy {
public:
    void CastSpecialAttack(const std::string& text)
    {
        std::cout << "Enemy attack: " << text << "with power ("
            << Power << std::endl;
    }
private:
    int Power = 999;
};
class EnemyAdapter {
private:
    LegacyEnemy legacyEnemy;

public:
    void CastSpecialAttack(const std::string& text)
    {
        std::string newText = text;
        for (char& c : newText) {
            c = std::toupper(c);
        }
        legacyEnemy.CastSpecialAttack(newText);
    }
};
void AdapterDemonstration(){
    ModernEnemy Enemy;
    EnemyAdapter EnemyAdapter;

    Enemy.CastSpecialAttack("Fireball");
    EnemyAdapter.CastSpecialAttack(
        "Fireball");
}
int main()
{    
    std::string input;
    while (true) {
        std::cout << "\n\tEnter 1-5:\n1 - Fasad\n2 - Proxy"
            << "\n3 - Composite\n4 - Adapter\n5 - Exit\n";
        std::cin >> input;
        if (input == "1") {
            FasadDemonstration();
        }
        else if (input == "2") {
            ProxyDemonstration();
        }
        else if (input == "3") {
            CompositeDemonstration();
        }
        else if (input == "4") {
            AdapterDemonstration();
        }
        else if (input == "5") {
            return 0;
        }
        else {
            std::cout << "\nIncorrect values, please try again\n";
        }
    }
}
