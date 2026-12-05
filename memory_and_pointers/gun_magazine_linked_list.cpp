#include <iostream>
#include <string>

// Konzept Skizzen:
// ../Bilder/Adventure-Game-Entities.jpg
// ../Bilder/system_architektur_speichermodell.png

struct BulletNode {
    std::string sAmmoType;
    int iDmg;
    BulletNode* pNext;
};

void vAddBullet(BulletNode*& pHead, const std::string& sAmmoType, int iDmg = 30) {
    BulletNode* pNewNode = new BulletNode{sAmmoType, iDmg, pHead};
    pHead = pNewNode;
}

class Gun {
    friend void vSwitchFireMode(Gun& gun);

private:
    const std::string p_sType;
    bool p_bAutomatic;
    BulletNode* p_pMagHead; // Top bullet in the magazine stack

public:
    Gun(const std::string& sType, bool bAutomatic, int iAmmo)
        : p_sType(sType), p_bAutomatic(bAutomatic), p_pMagHead(nullptr) {
        std::cout << "\nGun CREATED: " << p_sType << std::endl;
        for (int i = 0; i < iAmmo; ++i) {
            vAddBullet(p_pMagHead, "Standard");
        }
    }

    // Prevent shallow copy double-free
    Gun(const Gun&) = delete;
    Gun& operator=(const Gun&) = delete;

    ~Gun() {
        while (p_pMagHead != nullptr) {
            BulletNode* pTemp = p_pMagHead;
            p_pMagHead = p_pMagHead->pNext;
            delete pTemp;
        }
        std::cout << "Gun DESTROYED and magazine memory freed: " << p_sType << std::endl;
    }

    int iShoot(int iShots) {
        if (iShots <= 0) {
            std::cout << "Did not shoot." << std::endl;
            return 0;
        }

        int iTotalDmg = 0;
        int iRemainingShots = iShots;

        while (p_pMagHead != nullptr && iRemainingShots > 0) {
            BulletNode* pTemp = p_pMagHead;
            p_pMagHead = p_pMagHead->pNext;
            iTotalDmg += pTemp->iDmg;
            delete pTemp;
            --iRemainingShots;
        }

        if (iRemainingShots > 0) {
            std::cout << "Not enough ammo (" << iRemainingShots << " shots missing)." << std::endl;
        } else {
            std::cout << "All " << iShots << " shots fired." << std::endl;
        }

        std::cout << "Total Damage: " << iTotalDmg << std::endl;
        return iTotalDmg;
    }

    void vAusgeben() const {
        const BulletNode* pCurrent = p_pMagHead;
        int iAmmoCount = 0;

        while (pCurrent != nullptr) {
            ++iAmmoCount;
            pCurrent = pCurrent->pNext;
        }

        std::cout << "Weapon Type:     " << p_sType << "\n"
                  << "Ammunition left: " << iAmmoCount << "\n"
                  << "Fire Mode:       " << (p_bAutomatic ? "Full Auto" : "Semi Auto")
                  << std::endl;
    }
};

void vSwitchFireMode(Gun& gun) {
    gun.p_bAutomatic = !gun.p_bAutomatic;
}

int main() {
    Gun glock("Pistol", true, 30);
    glock.vAusgeben();
    glock.iShoot(10);
    glock.vAusgeben();
    vSwitchFireMode(glock);
    glock.vAusgeben();

    Gun sniper("AWP", false, 5);
    sniper.vAusgeben();
    std::cout << "\n";
    sniper.iShoot(3);
    sniper.vAusgeben();
    vSwitchFireMode(sniper);
    sniper.vAusgeben();
    sniper.iShoot(5); // Triggers empty magazine feedback

    return 0;
}
