#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

void printIndent(ostream &os, int indent) {
    os << string(max(0, indent), ' ');
}

class Entity {
protected:
    int id;
    string name;

public:
    Entity(int id, string name) : id(id), name(move(name)) {}
    virtual ~Entity() = default;

    int getId() const { return id; }
    const string &getName() const { return name; }

    virtual string getCategory() const = 0;
    virtual void printDetails(ostream &os, int indent = 0) const = 0;
};

class Person : public Entity {
private:
    string email;
    string phone;

public:
    Person(int id, string name, string email, string phone)
        : Entity(id, move(name)), email(move(email)), phone(move(phone)) {}

    string getCategory() const override { return "Person"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Email: " << email << ", Phone: " << phone << '\n';
    }
};

class Employee : public Person {
private:
    string department;
    string designation;
    double monthlySalary;

public:
    Employee(int id, string name, string email, string phone, string department,
             string designation, double monthlySalary)
        : Person(id, move(name), move(email), move(phone)),
          department(move(department)),
          designation(move(designation)),
          monthlySalary(max(0.0, monthlySalary)) {}

    virtual double annualCompensation() const { return monthlySalary * 12.0; }

    string getCategory() const override { return "Employee"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Department: " << department
           << ", Designation: " << designation
           << ", Monthly Salary: $" << fixed << setprecision(2) << monthlySalary
           << '\n';
    }
};

class Manager : public Employee {
private:
    vector<string> teamMembers;
    double annualBonus;

public:
    Manager(int id, string name, string email, string phone, string department,
            double monthlySalary, double annualBonus)
        : Employee(id, move(name), move(email), move(phone), move(department),
                   "Manager", monthlySalary),
          annualBonus(max(0.0, annualBonus)) {}

    void addTeamMember(const string &memberName) {
        if (!memberName.empty()) {
            teamMembers.push_back(memberName);
        }
    }

    double annualCompensation() const override {
        return Employee::annualCompensation() + annualBonus;
    }

    string getCategory() const override { return "Manager"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Team Size: " << teamMembers.size() << ", Total Annual Comp: $"
           << fixed << setprecision(2) << annualCompensation() << '\n';
        if (!teamMembers.empty()) {
            printIndent(os, indent + 2);
            os << "Team Members: ";
            for (size_t i = 0; i < teamMembers.size(); ++i) {
                os << teamMembers[i];
                if (i + 1 < teamMembers.size()) {
                    os << ", ";
                }
            }
            os << '\n';
        }
    }
};

class SalesRepresentative : public Employee {
private:
    string region;
    double monthlySalesTarget;
    double commissionRate;

public:
    SalesRepresentative(int id, string name, string email, string phone,
                        string department, double monthlySalary, string region,
                        double monthlySalesTarget, double commissionRate)
        : Employee(id, move(name), move(email), move(phone), move(department),
                   "Sales Representative", monthlySalary),
          region(move(region)),
          monthlySalesTarget(max(0.0, monthlySalesTarget)),
          commissionRate(max(0.0, commissionRate)) {}

    double annualCompensation() const override {
        const double annualTarget = monthlySalesTarget * 12.0;
        const double annualCommission = annualTarget * commissionRate;
        return Employee::annualCompensation() + annualCommission;
    }

    string getCategory() const override { return "SalesRepresentative"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Region: " << region << ", Annual Comp (target-based): $"
           << fixed << setprecision(2) << annualCompensation() << '\n';
    }
};

class Asset : public Entity {
private:
    string location;
    double purchaseValue;

public:
    Asset(int id, string name, string location, double purchaseValue)
        : Entity(id, move(name)),
          location(move(location)),
          purchaseValue(max(0.0, purchaseValue)) {}

    double getPurchaseValue() const { return purchaseValue; }

    virtual double depreciatedValue(int ageYears) const {
        const double yearlyRate = 0.10;
        const double factor = max(0.0, 1.0 - yearlyRate * ageYears);
        return purchaseValue * factor;
    }

    string getCategory() const override { return "Asset"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Location: " << location << ", Purchase Value: $"
           << fixed << setprecision(2) << purchaseValue << '\n';
    }
};

class Factory : public Asset {
private:
    int productionLines;
    int dailyCapacityCases;

public:
    Factory(int id, string name, string location, double purchaseValue,
            int productionLines, int dailyCapacityCases)
        : Asset(id, move(name), move(location), purchaseValue),
          productionLines(max(0, productionLines)),
          dailyCapacityCases(max(0, dailyCapacityCases)) {}

    string getCategory() const override { return "Factory"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Lines: " << productionLines
           << ", Capacity/day (cases): " << dailyCapacityCases << '\n';
    }
};

class Vehicle : public Asset {
private:
    string registrationNumber;
    string fuelType;

public:
    Vehicle(int id, string name, string location, double purchaseValue,
            string registrationNumber, string fuelType)
        : Asset(id, move(name), move(location), purchaseValue),
          registrationNumber(move(registrationNumber)),
          fuelType(move(fuelType)) {}

    string getCategory() const override { return "Vehicle"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Registration: " << registrationNumber
           << ", Fuel: " << fuelType << '\n';
    }
};

class Truck : public Vehicle {
private:
    double loadCapacityTons;
    bool refrigerated;

public:
    Truck(int id, string name, string location, double purchaseValue,
          string registrationNumber, string fuelType, double loadCapacityTons,
          bool refrigerated)
        : Vehicle(id, move(name), move(location), purchaseValue,
                  move(registrationNumber), move(fuelType)),
          loadCapacityTons(max(0.0, loadCapacityTons)),
          refrigerated(refrigerated) {}

    string getCategory() const override { return "Truck"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Load: " << fixed << setprecision(2) << loadCapacityTons
           << " tons, Refrigerated: " << (refrigerated ? "Yes" : "No") << '\n';
    }
};

class Product : public Entity {
private:
    string sku;
    double unitPrice;

public:
    Product(int id, string name, string sku, double unitPrice)
        : Entity(id, move(name)), sku(move(sku)), unitPrice(max(0.0, unitPrice)) {}

    double getUnitPrice() const { return unitPrice; }
    const string &getSku() const { return sku; }

    virtual double productionCostPerUnit() const = 0;

    string getCategory() const override { return "Product"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", SKU: " << sku << ", Unit Price: $" << fixed << setprecision(2)
           << unitPrice << '\n';
    }
};

class Beverage : public Product {
private:
    int volumeMl;

public:
    Beverage(int id, string name, string sku, double unitPrice, int volumeMl)
        : Product(id, move(name), move(sku), unitPrice),
          volumeMl(max(0, volumeMl)) {}

    double productionCostPerUnit() const override {
        return getUnitPrice() * 0.55;
    }

    string getCategory() const override { return "Beverage"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", SKU: " << getSku() << ", Volume: " << volumeMl
           << " ml, Unit Price: $" << fixed << setprecision(2) << getUnitPrice()
           << '\n';
    }
};

class CarbonatedDrink : public Beverage {
private:
    bool zeroSugar;
    double carbonationLevel;

public:
    CarbonatedDrink(int id, string name, string sku, double unitPrice,
                    int volumeMl, bool zeroSugar, double carbonationLevel)
        : Beverage(id, move(name), move(sku), unitPrice, volumeMl),
          zeroSugar(zeroSugar),
          carbonationLevel(max(0.0, carbonationLevel)) {}

    string getCategory() const override { return "CarbonatedDrink"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Unit Price: $" << fixed << setprecision(2) << getUnitPrice()
           << ", Zero Sugar: " << (zeroSugar ? "Yes" : "No")
           << ", Carbonation Level: " << carbonationLevel << '\n';
    }
};

class JuiceDrink : public Beverage {
private:
    double fruitPercent;

public:
    JuiceDrink(int id, string name, string sku, double unitPrice, int volumeMl,
               double fruitPercent)
        : Beverage(id, move(name), move(sku), unitPrice, volumeMl),
          fruitPercent(min(100.0, max(0.0, fruitPercent))) {}

    string getCategory() const override { return "JuiceDrink"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Unit Price: $" << fixed << setprecision(2) << getUnitPrice()
           << ", Fruit Content: " << fruitPercent << "%\n";
    }
};

class Package : public Product {
private:
    string material;
    int unitsPerCase;

public:
    Package(int id, string name, string sku, double unitPrice, string material,
            int unitsPerCase)
        : Product(id, move(name), move(sku), unitPrice),
          material(move(material)),
          unitsPerCase(max(0, unitsPerCase)) {}

    double productionCostPerUnit() const override {
        return getUnitPrice() * 0.35;
    }

    string getCategory() const override { return "Package"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Material: " << material << ", Units/Case: " << unitsPerCase
           << ", Unit Price: $" << fixed << setprecision(2) << getUnitPrice()
           << '\n';
    }
};

class Partner : public Entity {
private:
    string country;

public:
    Partner(int id, string name, string country)
        : Entity(id, move(name)), country(move(country)) {}

    string getCategory() const override { return "Partner"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Country: " << country << '\n';
    }
};

class Supplier : public Partner {
private:
    string suppliedMaterial;
    int leadTimeDays;

public:
    Supplier(int id, string name, string country, string suppliedMaterial,
             int leadTimeDays)
        : Partner(id, move(name), move(country)),
          suppliedMaterial(move(suppliedMaterial)),
          leadTimeDays(max(0, leadTimeDays)) {}

    string getCategory() const override { return "Supplier"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Material: " << suppliedMaterial
           << ", Lead Time: " << leadTimeDays << " days\n";
    }
};

class Retailer : public Partner {
private:
    int outletCount;

public:
    Retailer(int id, string name, string country, int outletCount)
        : Partner(id, move(name), move(country)),
          outletCount(max(0, outletCount)) {}

    string getCategory() const override { return "Retailer"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Outlets: " << outletCount << '\n';
    }
};

class ModernRetailer : public Retailer {
private:
    bool hasExclusiveContract;

public:
    ModernRetailer(int id, string name, string country, int outletCount,
                   bool hasExclusiveContract)
        : Retailer(id, move(name), move(country), outletCount),
          hasExclusiveContract(hasExclusiveContract) {}

    string getCategory() const override { return "ModernRetailer"; }

    void printDetails(ostream &os, int indent = 0) const override {
        printIndent(os, indent);
        os << "[" << getCategory() << "] ID: " << id << ", Name: " << name
           << ", Exclusive Contract: "
           << (hasExclusiveContract ? "Yes" : "No") << '\n';
    }
};

class CocaColaCompany {
private:
    string companyName;
    string headquarters;
    vector<shared_ptr<Entity>> entities;

public:
    CocaColaCompany(string companyName, string headquarters)
        : companyName(move(companyName)), headquarters(move(headquarters)) {}

    template <typename T, typename... Args>
    shared_ptr<T> addEntity(Args &&...args) {
        static_assert(is_base_of<Entity, T>::value,
                      "T must inherit from Entity.");
        auto object = make_shared<T>(forward<Args>(args)...);
        entities.push_back(object);
        return object;
    }

    double totalAnnualPayroll() const {
        double total = 0.0;
        for (const auto &entity : entities) {
            auto employee = dynamic_pointer_cast<Employee>(entity);
            if (employee) {
                total += employee->annualCompensation();
            }
        }
        return total;
    }

    double totalDepreciatedAssetValue(int ageYears) const {
        double total = 0.0;
        for (const auto &entity : entities) {
            auto asset = dynamic_pointer_cast<Asset>(entity);
            if (asset) {
                total += asset->depreciatedValue(ageYears);
            }
        }
        return total;
    }

    double averageUnitPrice() const {
        double sum = 0.0;
        int count = 0;
        for (const auto &entity : entities) {
            auto product = dynamic_pointer_cast<Product>(entity);
            if (product) {
                sum += product->getUnitPrice();
                ++count;
            }
        }
        return (count == 0) ? 0.0 : sum / static_cast<double>(count);
    }

    void printCategorySummary(ostream &os) const {
        map<string, int> categoryCount;
        for (const auto &entity : entities) {
            ++categoryCount[entity->getCategory()];
        }
        os << "\nCategory Summary:\n";
        for (const auto &item : categoryCount) {
            os << "  " << left << setw(20) << item.first << " : " << item.second
               << '\n';
        }
    }

    void printFullReport(ostream &os) const {
        os << "===== " << companyName << " =====\n";
        os << "Headquarters: " << headquarters << '\n';
        os << "Total Entities Registered: " << entities.size() << "\n\n";

        os << "Entities:\n";
        for (const auto &entity : entities) {
            entity->printDetails(os, 2);
        }

        os << "\nFinancial Snapshot:\n";
        os << "  Annual Payroll: $" << fixed << setprecision(2)
           << totalAnnualPayroll() << '\n';
        os << "  Depreciated Asset Value (3 years): $" << fixed
           << setprecision(2) << totalDepreciatedAssetValue(3) << '\n';
        os << "  Average Product Unit Price: $" << fixed << setprecision(2)
           << averageUnitPrice() << '\n';

        printCategorySummary(os);
    }
};

int main() {
    CocaColaCompany cocaCola("The Coca-Cola Company", "Atlanta, Georgia, USA");
    int idCounter = 1;

    auto manager = cocaCola.addEntity<Manager>(
        idCounter++, "Sophia Turner", "sophia.turner@cocacola.com",
        "+1-404-555-0100", "Operations", 13500.0, 22000.0);
    manager->addTeamMember("Rohan Sharma");
    manager->addTeamMember("Emma Lewis");
    manager->addTeamMember("Carlos Ruiz");

    cocaCola.addEntity<SalesRepresentative>(
        idCounter++, "Rohan Sharma", "rohan.sharma@cocacola.com",
        "+1-404-555-0101", "Sales", 7200.0, "South Zone", 250000.0, 0.015);

    cocaCola.addEntity<Factory>(idCounter++, "Atlanta Bottling Plant",
                                "Atlanta, GA", 52000000.0, 18, 98000);
    cocaCola.addEntity<Truck>(idCounter++, "Distribution Truck TX-09",
                              "Dallas, TX", 180000.0, "TX09-CC-7788", "Diesel",
                              18.0, true);

    cocaCola.addEntity<CarbonatedDrink>(idCounter++, "Coca-Cola Original",
                                        "CC-ORIG-500", 1.45, 500, false, 4.6);
    cocaCola.addEntity<CarbonatedDrink>(idCounter++, "Coca-Cola Zero Sugar",
                                        "CC-ZERO-500", 1.50, 500, true, 4.5);
    cocaCola.addEntity<JuiceDrink>(idCounter++, "Minute Maid Orange",
                                   "MM-ORG-1000", 2.10, 1000, 48.0);
    cocaCola.addEntity<Package>(idCounter++, "PET Bottle 500ml",
                                "PK-PET-500", 0.16, "PET", 24);

    cocaCola.addEntity<Supplier>(idCounter++, "Global Sugar Mills",
                                 "United States", "Refined Sugar", 5);
    cocaCola.addEntity<ModernRetailer>(idCounter++, "MegaMart",
                                       "United States", 1200, true);

    cocaCola.printFullReport(cout);
    return 0;
}
