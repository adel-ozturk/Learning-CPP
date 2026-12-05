#include <iostream>

class Cost; // forward declaration for Revenue's friend signature

class Revenue {
    friend bool bIsProfitable(const Cost& cost, const Revenue& revenue);

private:
    int p_iRevenue;

public:
    explicit Revenue(int iRevenue) : p_iRevenue(iRevenue) {
        std::cout << "Revenue created: " << p_iRevenue << std::endl;
    }
};

class Cost {
    friend bool bIsProfitable(const Cost& cost, const Revenue& revenue);

private:
    int p_iCost;

public:
    explicit Cost(int iCost) : p_iCost(iCost) {
        std::cout << "Cost created: " << p_iCost << std::endl;
    }
};

bool bIsProfitable(const Cost& cost, const Revenue& revenue) {
    return revenue.p_iRevenue > cost.p_iCost;
}

int main() {
    Cost projectCost(800);
    Revenue projectRevenue(1000);

    std::cout << (bIsProfitable(projectCost, projectRevenue) ? "Profit made\n" : "Loss made\n");

    Cost highCost(1500);
    Revenue lowRevenue(900);
    std::cout << (bIsProfitable(highCost, lowRevenue) ? "Profit made\n" : "Loss made\n");

    return 0;
}
