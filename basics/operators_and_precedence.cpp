#include <iostream>

void vShowScoreCalculations();
void vShowLevelQualifications();
void vShowDamagePrecedence();

int main() {
    vShowScoreCalculations();
    std::cout << "\n";
    vShowLevelQualifications();
    std::cout << "\n";
    vShowDamagePrecedence();
    return 0;
}

void vShowScoreCalculations() {
    std::cout << "=== Score Calculations ===" << std::endl;
    int iBaseScore = 85;
    int iBonusPoints = 15;
    int iTimeBonus = 10;

    int iTotalScore = iBaseScore + iBonusPoints + iTimeBonus;
    int iAveragePerSection = iTotalScore / 3;
    int iRemainder = iTotalScore % 10;

    std::cout << "Total Score: " << iTotalScore << std::endl;
    std::cout << "Average per section (int): " << iAveragePerSection << std::endl;
    std::cout << "Score remainder (mod 10): " << iRemainder << std::endl;
}

void vShowLevelQualifications() {
    std::cout << "=== Level Qualifications ===" << std::endl;
    int iPlayerLevel = 8;
    int iPlayerScore = 1550;
    int iMinLevel = 5;
    int iMinScore = 1000;
    int iHighScoreThreshold = 1500;
    bool bHasCompleteMap = true;

    bool bLevelQualified = iPlayerLevel >= iMinLevel;
    bool bScoreQualified = iPlayerScore >= iMinScore;
    bool bBasicAchievement = bLevelQualified && bScoreQualified;
    bool bSpecialAchievement = bBasicAchievement && bHasCompleteMap;
    bool bAnyQualification = bLevelQualified || bScoreQualified;
    bool bHighScoreReached = iPlayerScore > iHighScoreThreshold;
    bool bEliteAchievement = bSpecialAchievement && bHighScoreReached;

    std::cout << "Level qualified: " << (bLevelQualified ? "Yes" : "No") << std::endl;
    std::cout << "Score qualified: " << (bScoreQualified ? "Yes" : "No") << std::endl;
    std::cout << "Basic achievement: " << (bBasicAchievement ? "Earned" : "Not earned") << std::endl;
    std::cout << "Special achievement: " << (bSpecialAchievement ? "Earned" : "Not earned") << std::endl;
    std::cout << "Any qualification: " << (bAnyQualification ? "Yes" : "No") << std::endl;
    std::cout << "Elite achievement: " << (bEliteAchievement ? "Yes" : "No") << std::endl;
}

void vShowDamagePrecedence() {
    std::cout << "=== Operator Precedence ===" << std::endl;
    int iBaseDamage = 10;
    int iWeaponBonus = 5;
    int iStrengthMultiplier = 2;

    int iDamageWithoutParens = iBaseDamage + iWeaponBonus * iStrengthMultiplier;
    int iDamageWithParens = (iBaseDamage + iWeaponBonus) * iStrengthMultiplier;

    std::cout << "Damage without parentheses: " << iDamageWithoutParens << std::endl;
    std::cout << "Damage with parentheses: " << iDamageWithParens << std::endl;

    int iLevel = 5;
    int iExperience = 100;
    bool bIsAdvanced = (iLevel > 3) && (iExperience >= 50 * 2);
    std::cout << "Advanced player: " << (bIsAdvanced ? "Yes" : "No") << std::endl;
}
