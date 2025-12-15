#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
// =========================
// Part 1: Employee
// =========================
class Employee {
private:
    string name_;
    string employeeNumber_; // can be int or string per instructions
    string hireDate_;

public:
    // Preconditions: none
    // Postconditions: creates an Employee with empty/default fields
    Employee() : name_(""), employeeNumber_(""), hireDate_("") {}

    // Preconditions: name/empNo/hireDate should be meaningful strings
    // Postconditions: stores the provided values
    Employee(const string& name, const string& empNo, const string& hireDate)
        : name_(name), employeeNumber_(empNo), hireDate_(hireDate) {}

    // Accessors
    // Preconditions: object exists
    // Postconditions: returns the stored field
    string getName() const { return name_; }
    string getEmployeeNumber() const { return employeeNumber_; }
    string getHireDate() const { return hireDate_; }

    // Mutators
    // Preconditions: value should be meaningful
    // Postconditions: replaces stored field with the provided value
    void setName(const string& name) { name_ = name; }
    void setEmployeeNumber(const string& empNo) { employeeNumber_ = empNo; }
    void setHireDate(const string& hireDate) { hireDate_ = hireDate; }

    // Preconditions: object fields may be empty or set
    // Postconditions: prints all Employee info
    void printEmployee() const {
        cout << "Name: " << name_ << "\n";
        cout << "Employee Number: " << employeeNumber_ << "\n";
        cout << "Hire Date: " << hireDate_ << "\n";
    }
};

// =========================
// Part 2: ProductionWorker : Employee
// =========================
class ProductionWorker : public Employee {
private:
    int shift_;          // 1 = day, 2 = night
    double hourlyRate_;  // >= 0

    static int normalizeShift(int shift) {
        return (shift == 1 || shift == 2) ? shift : 1; // default to day
    }

    static double normalizeRate(double rate) {
        return (rate >= 0.0) ? rate : 0.0;
    }

public:
    // Preconditions: none
    // Postconditions: base Employee default + day shift + $0 rate
    ProductionWorker()
        : Employee(), shift_(1), hourlyRate_(0.0) {}

    // Preconditions: shift should be 1 or 2; rate should be >= 0
    // Postconditions: initializes base Employee via initializer list + stores shift/rate
    ProductionWorker(const string& name, const string& empNo, const string& hireDate,
                     int shift, double hourlyRate)
        : Employee(name, empNo, hireDate),
          shift_(normalizeShift(shift)),
          hourlyRate_(normalizeRate(hourlyRate)) {}

    // Accessors
    int getShift() const { return shift_; }
    double getHourlyPayRate() const { return hourlyRate_; }

    // Preconditions: shift must be 1 or 2
    // Postconditions: shift is set (invalid values become 1)
    void setShift(int shift) { shift_ = normalizeShift(shift); }

    // Preconditions: rate >= 0
    // Postconditions: hourlyRate is set (invalid becomes 0)
    void setHourlyPayRate(double rate) { hourlyRate_ = normalizeRate(rate); }

    // Preconditions: object exists
    // Postconditions: prints Employee info + ProductionWorker info
    void printProductionWorker() const {
        printEmployee(); // explicit reuse (no virtual needed)
        cout << "Shift: " << (shift_ == 1 ? "Day (1)" : "Night (2)") << "\n";
        cout << "Hourly Pay Rate: $" << fixed << setprecision(2) << hourlyRate_ << "\n";
    }
};

// =========================
// Part 3: ShiftSupervisor : Employee
// =========================
class ShiftSupervisor : public Employee {
private:
    double annualSalary_;          // >= 0
    double annualProductionBonus_; // >= 0

    static double normalizeMoney(double x) {
        return (x >= 0.0) ? x : 0.0;
    }

public:
    // Preconditions: none
    // Postconditions: base Employee default + $0 values
    ShiftSupervisor()
        : Employee(), annualSalary_(0.0), annualProductionBonus_(0.0) {}

    // Preconditions: salary/bonus >= 0
    // Postconditions: initializes base Employee + stores salary/bonus
    ShiftSupervisor(const string& name, const string& empNo, const string& hireDate,
                    double annualSalary, double annualBonus)
        : Employee(name, empNo, hireDate),
          annualSalary_(normalizeMoney(annualSalary)),
          annualProductionBonus_(normalizeMoney(annualBonus)) {}

    // Accessors
    double getAnnualSalary() const { return annualSalary_; }
    double getAnnualProductionBonus() const { return annualProductionBonus_; }

    // Mutators
    void setAnnualSalary(double salary) { annualSalary_ = normalizeMoney(salary); }
    void setAnnualProductionBonus(double bonus) { annualProductionBonus_ = normalizeMoney(bonus); }

    // Preconditions: object exists
    // Postconditions: prints Employee info + Supervisor info
    void printShiftSupervisor() const {
        printEmployee();
        cout << "Annual Salary: $" << fixed << setprecision(2) << annualSalary_ << "\n";
        cout << "Annual Production Bonus: $" << fixed << setprecision(2) << annualProductionBonus_ << "\n";
    }
};

// =========================
// Part 4: TeamLeader : ProductionWorker
// =========================
class TeamLeader : public ProductionWorker {
private:
    double monthlyBonus_;        // >= 0
    int requiredTrainingHours_;  // >= 0
    int attendedTrainingHours_;  // >= 0

    static double normalizeMoney(double x) { return (x >= 0.0) ? x : 0.0; }
    static int normalizeHours(int h) { return (h >= 0) ? h : 0; }

public:
    // Preconditions: none
    // Postconditions: ProductionWorker default + TeamLeader default fields
    TeamLeader()
        : ProductionWorker(), monthlyBonus_(0.0), requiredTrainingHours_(0), attendedTrainingHours_(0) {}

    // Preconditions: shift 1/2, rates/money >= 0, hours >= 0
    // Postconditions: initializes ProductionWorker (and therefore Employee) via initializer list
    TeamLeader(const string& name, const string& empNo, const string& hireDate,
               int shift, double hourlyRate,
               double monthlyBonus, int requiredHours, int attendedHours)
        : ProductionWorker(name, empNo, hireDate, shift, hourlyRate),
          monthlyBonus_(normalizeMoney(monthlyBonus)),
          requiredTrainingHours_(normalizeHours(requiredHours)),
          attendedTrainingHours_(normalizeHours(attendedHours)) {}

    // Accessors
    double getMonthlyBonus() const { return monthlyBonus_; }
    int getRequiredTrainingHours() const { return requiredTrainingHours_; }
    int getAttendedTrainingHours() const { return attendedTrainingHours_; }

    // Mutators
    void setMonthlyBonus(double b) { monthlyBonus_ = normalizeMoney(b); }
    void setRequiredTrainingHours(int h) { requiredTrainingHours_ = normalizeHours(h); }
    void setAttendedTrainingHours(int h) { attendedTrainingHours_ = normalizeHours(h); }

    // Preconditions: object exists
    // Postconditions: prints ProductionWorker info + TeamLeader info
    void printTeamLeader() const {
        printProductionWorker(); // explicit reuse chain
        cout << "Monthly Bonus: $" << fixed << setprecision(2) << monthlyBonus_ << "\n";
        cout << "Required Training Hours: " << requiredTrainingHours_ << "\n";
        cout << "Attended Training Hours: " << attendedTrainingHours_ << "\n";
    }
};

// =========================
// Client code (main) - required test objects
// =========================
int main() {
    cout << "=== Production Workers (2) ===\n";
    ProductionWorker pw1("Alice Carter", "PW-1001", "2023-04-15", 1, 21.50);
    ProductionWorker pw2("Brian Lee",    "PW-1002", "2022-11-03", 2, 24.75);

    cout << "\n-- ProductionWorker #1 --\n";
    pw1.printProductionWorker();
    cout << "\n-- ProductionWorker #2 --\n";
    pw2.printProductionWorker();

    cout << "\n=== Shift Supervisor (1) ===\n";
    ShiftSupervisor ss("Carla Gomez", "SS-2001", "2020-06-01", 68000.00, 4500.00);
    cout << "\n-- ShiftSupervisor --\n";
    ss.printShiftSupervisor();

    cout << "\n=== Team Leader (1) ===\n";
    TeamLeader tl("Derek Patel", "TL-3001", "2021-09-10",
                  1, 27.25,   // shift, hourly
                  650.00,     // monthly bonus
                  20,         // required training hours
                  16);        // attended training hours

    cout << "\n-- TeamLeader --\n";
    tl.printTeamLeader();

    return 0;
}
