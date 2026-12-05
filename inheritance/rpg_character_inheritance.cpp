#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Character {
private:
    std::string p_sName;

protected:
    int p_iHealth;
    int p_iSpeed;

public:
    Character(const std::string& sName, int iHealth, int iSpeed)
        : p_sName(sName), p_iHealth(iHealth), p_iSpeed(iSpeed) {
        std::cout << "Character " << p_sName << " created" << std::endl;
    }

    // virtual so deleting via Character* runs derived destructors
    virtual ~Character() {
        std::cout << "Character " << p_sName << " destroyed" << std::endl;
    }

    virtual void vDisplayStats() const {
        std::cout << "Name: " << p_sName
                  << " | Health: " << p_iHealth
                  << " | Speed: " << p_iSpeed << std::endl;
    }

    std::string sGetName() const { return p_sName; }
    int iGetHealth() const { return p_iHealth; }

    void vSetHealth(int iHealth) {
        p_iHealth = (iHealth >= 0) ? iHealth : 0;
    }
};

class Warrior : public Character {
private:
    int p_iStrength;

public:
    Warrior(const std::string& sName, int iHealth, int iSpeed, int iStrength)
        : Character(sName, iHealth, iSpeed), p_iStrength(iStrength) {
        std::cout << "Warrior " << sGetName() << " created (strength: " << p_iStrength << ")" << std::endl;
    }

    ~Warrior() override {
        std::cout << "Warrior " << sGetName() << " destroyed" << std::endl;
    }

    void vDisplayStats() const override {
        Character::vDisplayStats();
        std::cout << "Class: Warrior | Strength: " << p_iStrength << std::endl;
    }

    void vAttack() const {
        int iDamage = p_iStrength + (p_iSpeed / 2);
        std::cout << sGetName() << " attacks for " << iDamage << " damage!" << std::endl;
    }
};

class Mage : public Character {
private:
    int p_iMana;

public:
    Mage(const std::string& sName, int iHealth, int iSpeed, int iMana)
        : Character(sName, iHealth, iSpeed), p_iMana(iMana) {
        std::cout << "Mage " << sGetName() << " created (mana: " << p_iMana << ")" << std::endl;
    }

    ~Mage() override {
        std::cout << "Mage " << sGetName() << " destroyed" << std::endl;
    }

    void vDisplayStats() const override {
        Character::vDisplayStats();
        std::cout << "Class: Mage | Mana: " << p_iMana << std::endl;
    }

    void vCastSpell() {
        if (p_iMana >= 10) {
            int iDamage = (p_iMana / 2) + p_iSpeed;
            p_iMana -= 10;
            std::cout << sGetName() << " casts a spell for " << iDamage
                      << " damage! (Remaining mana: " << p_iMana << ")" << std::endl;
        } else {
            std::cout << sGetName() << " has insufficient mana!" << std::endl;
        }
    }
};

int main() {
    std::cout << "=== RPG Character Inheritance Demo ===" << std::endl;

    Mage mage1("Dumbledore", 100, 15, 50);
    mage1.vDisplayStats();
    mage1.vCastSpell();

    std::cout << std::endl;

    Warrior warrior1("Barbarian", 150, 12, 45);
    warrior1.vDisplayStats();
    warrior1.vAttack();

    std::cout << "\n--- Polymorphic Party Overview ---\n";
    std::vector<std::unique_ptr<Character>> vecParty;
    vecParty.push_back(std::make_unique<Mage>("Gandalf", 120, 18, 80));
    vecParty.push_back(std::make_unique<Warrior>("Aragorn", 160, 20, 55));

    for (const auto& pMember : vecParty) {
        pMember->vDisplayStats();
    }

    std::cout << "\n--- Cleanup ---\n";
    return 0;
}
