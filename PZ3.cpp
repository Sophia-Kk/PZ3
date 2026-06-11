#include <iostream>
#include <string>

class Employee {
protected:
    std::string name;

public:
    Employee() {
        name = "Unknown";
    }

    Employee(std::string empName) {
        if (empName.empty()) {
            name = "Unknown";
        } else {
            name = empName;
        }
    }

    Employee(const Employee& other) {
        name = other.name;
    }

    virtual ~Employee() {}

    virtual double CalculateSalary(int days) const = 0;
    virtual void Print() const = 0;
};

class HourlyEmployee : public Employee {
private:
    double hourlyRate;
    int hoursPerDay;

public:
    HourlyEmployee() : Employee() {
        hourlyRate = 0.0;
        hoursPerDay = 0;
    }

    HourlyEmployee(std::string empName, double rate, int hours) : Employee(empName) {
        if (rate >= 0.0) {
            hourlyRate = rate;
        } else {
            hourlyRate = 0.0;
        }

        if (hours >= 0) {
            hoursPerDay = hours;
        } else {
            hoursPerDay = 0;
        }
    }

    HourlyEmployee(const HourlyEmployee& other) : Employee(other) {
        hourlyRate = other.hourlyRate;
        hoursPerDay = other.hoursPerDay;
    }

    double CalculateSalary(int days) const override {
        return days * hoursPerDay * hourlyRate;
    }

    void Print() const override {
        std::cout << "Hourly: " << name 
                  << ", rate=" << hourlyRate 
                  << ", h/day=" << hoursPerDay << "\n";
    }
};

class SalariedEmployee : public Employee {
private:
    double monthlySalary;

public:
    SalariedEmployee() : Employee() {
        monthlySalary = 0.0;
    }

    SalariedEmployee(std::string empName, double salary) : Employee(empName) {
        if (salary >= 0.0) {
            monthlySalary = salary;
        } else {
            monthlySalary = 0.0;
        }
    }

    SalariedEmployee(const SalariedEmployee& other) : Employee(other) {
        monthlySalary = other.monthlySalary;
    }

    double CalculateSalary(int days) const override {
        return (monthlySalary / 30.0) * days;
    }

    void Print() const override {
        std::cout << "Salaried: " << name 
                  << ", monthly=" << monthlySalary << "\n";
    }
};

class CommissionEmployee : public Employee {
private:
    double baseDailyRate;
    double dailyBonus;

public:
    CommissionEmployee() : Employee() {
        baseDailyRate = 0.0;
        dailyBonus = 0.0;
    }

    CommissionEmployee(std::string empName, double base, double bonus) : Employee(empName) {
        if (base >= 0.0) {
            baseDailyRate = base;
        } else {
            baseDailyRate = 0.0;
        }

        if (bonus >= 0.0) {
            dailyBonus = bonus;
        } else {
            dailyBonus = 0.0;
        }
    }

    CommissionEmployee(const CommissionEmployee& other) : Employee(other) {
        baseDailyRate = other.baseDailyRate;
        dailyBonus = other.dailyBonus;
    }

    double CalculateSalary(int days) const override {
        return (baseDailyRate + dailyBonus) * days;
    }

    void Print() const override {
        std::cout << "Commission: " << name 
                  << ", base=" << baseDailyRate 
                  << ", bonus=" << dailyBonus << "\n";
    }
};

class PayrollContainer {
private:
    Employee** list;
    int capacity;
    int count;

public:
    PayrollContainer() {
        capacity = 5;
        count = 0;
        list = new Employee*[capacity];
    }

    PayrollContainer(const PayrollContainer&) = delete;
    PayrollContainer& operator=(const PayrollContainer&) = delete;

    ~PayrollContainer() {
        for (int i = 0; i < count; ++i) {
            delete list[i];
        }
        delete[] list;
    }

    void AddEmployee(Employee* emp) {
        if (count == capacity) {
            capacity *= 2;
            Employee** newList = new Employee*[capacity];
            for (int i = 0; i < count; ++i) {
                newList[i] = list[i];
            }
            delete[] list;
            list = newList;
        }
        list[count] = emp;
        count++;
    }

    double CalculateTotalFund(int days) const {
        double total = 0.0;
        for (int i = 0; i < count; ++i) {
            total += list[i]->CalculateSalary(days);
        }
        return total;
    }

    void PrintDetailedReport(int days) const {
        for (int i = 0; i < count; ++i) {
            list[i]->Print();
            std::cout << " -> Salary for " << days << " days: " 
                      << list[i]->CalculateSalary(days) << "\n\n";
        }
    }
};

int main() {
    PayrollContainer company;

    company.AddEmployee(new HourlyEmployee("Ivan", 20.5, 8));
    company.AddEmployee(new SalariedEmployee("Anna", 30000.0));
    company.AddEmployee(new CommissionEmployee("Oleg", 500.0, 250.0));

    int periodInDays = 14;

    std::cout << "--- Staff Details and Individual Salaries ---\n\n";
    company.PrintDetailedReport(periodInDays);

    std::cout << "Total payroll fund for " << periodInDays << " days: " 
              << company.CalculateTotalFund(periodInDays) << "\n";

    return 0;
}
