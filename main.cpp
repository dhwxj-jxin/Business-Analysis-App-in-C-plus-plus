#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <iomanip>
using namespace std;

//SIMPLE COST BENEFIT ANALYSIS
void costBenefitAnalysis() {
    int n;
    cout << "Enter the number of projects: ";
    cin >> n;

    vector<double> costs(n), benefits(n), bcr(n), netBenefits(n);
    double maxBCR = 0;
    int bestProjectIndex = -1; 

    cout << "Enter the costs & benefits for each project:\n";
    for (int i = 0; i < n; i++) {
        cout << "Cost: ";
        cin >> costs[i];
        cout << "Benefit: ";
        cin >> benefits[i];
        bcr[i] = benefits[i] / costs[i];
        cout <<"The Benefit-Cost Ratio for project " << i+1 << " is: " << bcr[i] << endl;
        netBenefits[i] = (benefits[i] - costs[i]);

        if(bcr[i]>maxBCR){
            maxBCR = bcr[i];
            bestProjectIndex= i; 
        }

            }
    if (bestProjectIndex != -1) {
        cout << "\nThe project with the highest Benefit-Cost Ratio is Project " << bestProjectIndex + 1 << ":\n";
        cout << "  BCR: " << maxBCR << endl;
        cout << "  Net Benefit: " << netBenefits[bestProjectIndex] << endl;} 
    else {cout << "\nNo valid project data was entered.\n";}}

//DISCOUNTED COST BEENFIT ANALYSIS
void discountedCBA(){
  int n;
  double discountrate;
  cout<<"Enter the Discount Rate: "; 
  cin>> discountrate;

  cout<<"Enter the number of projects: "; 
  cin >> n;

  vector<vector<double>> costs(n), benefits(n); 
  //Outer vector: Each element represents a specific project.
  //Inner vector: Each element represents a yearly cost or benefit for that project.

  for (int i = 0; i < n; i++) {
      int years;
      cout << "Enter the number of years for Project " << i + 1 << ": ";
      cin >> years;

      costs[i].resize(years); 
      benefits[i].resize(years);
    //These lines change the size of the individual vectors at index i (corresponding to a specific project) to years. Resizing ensures that the inner vector has the necessary space to store years number of elements. 
      cout << "Enter costs and benefits for " << years << " years:\n";
      for (int j = 0; j < years; j++) {
          cout << "    Year " << j + 1 << " - Cost: ";
          cin >> costs[i][j];
          cout << "    Year " << j + 1 << " - Benefit: ";
          cin >> benefits[i][j];
      }
  }
  for (int i = 0; i < n; i++) {
      double discountedNetBenefit = 0, discountedCost = 0, discountedBenefit = 0;
      for (int j = 0; j < costs[i].size(); j++) {
          discountedCost += costs[i][j] / pow(1 + (discountrate/100), j + 1);
          discountedBenefit += benefits[i][j] / pow(1 + (discountrate/100), j + 1);
      }
      discountedNetBenefit = discountedBenefit - discountedCost;
      cout << "Project " << i + 1 << ": Discounted Net Benefit = " << discountedNetBenefit
           << ", Discounted BCR = " << discountedBenefit / discountedCost << "\n";
  }
}

//BREAK EVEN ANALYSIS 
void breakevenPT(vector<double> &price, vector<double> &variable_cost, vector<double> &sales_mix) {
  int n;
  cout << "Enter the number of product: ";
  cin >> n;
  price.resize(n);
  variable_cost.resize(n);
  sales_mix.resize(n);

  double total_FC = 0; // Total Fixed Costs
  double wacm = 0;     // Weighted Average Contribution Margin

  cout << "The Contributed Margin for product: (Price-Variable Cost)*Sales Mix";
  cout << "Weighted Break-Even Quantity Q = Total Fixed Cost/WACM" << endl;
  cout << "Weighted Average Contribution Margin => WACM";
  cout << endl;
  cout << "Enter the fixed cost of the running this business: " << endl;
  cin >> total_FC;
  cout << "Enter the details for each product:\n";
  for (int i = 0; i < n; i++) {
    cout << "Product " << i + 1 << ":\n";
    cout << "   Price: ";
    cin >> price[i];
    cout << "   Variable cost: ";
    cin >> variable_cost[i];
    cout << "   Sales mix: ";
    cin >> sales_mix[i];

    // Contribution Margin for each product
    double cm = (price[i] - variable_cost[i]) * sales_mix[i];
    cout << "   The Contribution Margin for product " << i + 1 << ": " << cm
         << endl;

    // Add to total fixed costs and weighted average contribution margin
    wacm += cm;
  }
  // Calculate Break-Even Quantity
  double break_even_quantity = total_FC / wacm;

  cout << "\nTotal Fixed Costs: " << total_FC << endl;
  cout << "Weighted Average Contribution Margin (WACM): " << wacm << endl;
  cout << "Break-Even Quantity (Total Units): " << break_even_quantity << endl;

  for (int i = 0; i < n; i++) {
    cout << "Unit Allocation for Product " << i + 1 << ": "
         << break_even_quantity * sales_mix[i] << endl;
  }
}

//PROFIT FORECASTING
void forecasting(
const vector<double>& quantity, 
const vector<double>& selling_price, 
const vector<double>& cost_price, 
double& slope, 
double& intercept){
  int n = quantity.size();
  vector<double> profit(n);
  double total_quantity = 0, total_profit=0, sumQxP=0, sumX2=0;

  for(int i=0; i<n; i++){
    profit[i] = selling_price[i]-cost_price[i];
    total_quantity += quantity[i];
    total_profit += profit[i];
    sumQxP += quantity[i] * profit[i];
    sumX2 += pow(quantity[i], 2);
  }
  double meanQ = total_quantity / n;
  double meanP = total_profit / n; 
  double sdXY=0, varianceX=0; 
  for(int i=0; i<n; i++){
    sdXY += (quantity[i]-meanQ)*(profit[i]-meanP);
    varianceX+=pow((quantity[i]-meanQ),2);
  }
  slope=(sdXY)/(varianceX);
  intercept= meanP-(slope*meanQ);
  cout<<"Profit forecasting model has been successfully trained"<<endl; 
  cout<< "This is the equation of the line of best fit: P= "<<slope<<"Q + "<<intercept<<endl;
}
double predictprofit(double predictQ, double slope, double intercept){
  return slope*predictQ + intercept;
}

//BUSINESS CYCLE ANALYSIS 
vector<double> calculateGrowthRates(const vector<double>& gdp) {
    vector<double> growthRates(gdp.size() - 1);
    for (size_t i = 1; i < gdp.size(); i++) {
        growthRates[i - 1] = ((gdp[i] - gdp[i - 1]) / gdp[i - 1]) * 100;
    }
    return growthRates;
}
void phases(const vector<double>& growthRates){
    cout << "\nBusiness Cycle Phases:\n";
    for (size_t i = 0; i < growthRates.size(); i++){
        cout<<"Year "<<i+1<< " to Year "<< i+2<< " : ";
        if(growthRates[i]>0){
            cout<<"Expansion\n";}
        else if(growthRates[i]==0){
            cout<<"Stable\n";}
        else{cout<<"Contraction\n";}

    }
}
void businesscycle(){
    int n;
    cout<<"Enter the number of years for GDP data: ";
    cin>> n; 

    vector <double> gdp(n);
    cout<< "Enter the GDP values for each year:\n";
    for(int i=0; i<n; i++){
        cout<<"Year "<< i+1<<": ";
        cin>> gdp[i];
    }
    vector<double> growthRates = calculateGrowthRates(gdp);
    cout << "\nGDP Growth Rates (%):\n";
    for (size_t i = 0; i < growthRates.size(); i++) {
        cout << "Year " << i + 1 << " to Year " << i + 2 << ": " << fixed << setprecision(2) << growthRates[i] << "%\n";
        }
    phases(growthRates);
}

//ERP SYSTEM 
struct Employee {int id; string name; string position; double salary;};
struct InventoryItem {int id; string name; int quantity; double price;};

class ERPSystem {
private:
    vector<Employee> employees;
    vector<InventoryItem> inventory;

    // Utility to find an employee by ID
    int findEmployeeById(int id) {
        for (size_t i = 0; i < employees.size(); i++) {
            if (employees[i].id == id) return i;
        }
        return -1; // Not found
    }

    // Utility to find an inventory item by ID
    int findItemById(int id) {
        for (size_t i = 0; i < inventory.size(); i++) {
            if (inventory[i].id == id) return i;
        }
        return -1; // Not found
    }

public:
    // Add a new employee
    void addEmployee() {
        Employee e;
        cout << "Enter Employee ID: ";
        cin >> e.id;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, e.name);
        cout << "Enter Position: ";
        getline(cin, e.position);
        cout << "Enter Salary: ";
        cin >> e.salary;
        employees.push_back(e);
        cout << "Employee added successfully.\n";
    }

    // View all employees
    void viewEmployees() {
        if (employees.empty()) {
            cout << "No employees available.\n";
            return;
        }
        cout << "\nEmployee List:\n";
        for (const auto& e : employees) {
            cout << "ID: " << e.id << ", Name: " << e.name << ", Position: " << e.position << ", Salary: " << e.salary << endl;
        }
    }

    // Add a new inventory item
    void addItem() {
        InventoryItem item;
        cout << "Enter Item ID: ";
        cin >> item.id;
        cin.ignore();
        cout << "Enter Item Name: ";
        getline(cin, item.name);
        cout << "Enter Quantity: ";
        cin >> item.quantity;
        cout << "Enter Price: ";
        cin >> item.price;
        inventory.push_back(item);
        cout << "Item added successfully.\n";
    }

    // View inventory items
    void viewInventory() {
        if (inventory.empty()) {
            cout << "No inventory items available.\n";
            return;
        }
        cout << "\nInventory List:\n";
        for (const auto& item : inventory) {
            cout << "ID: " << item.id << ", Name: " << item.name << ", Quantity: " << item.quantity << ", Price: " << item.price << endl;
        }
    }

    // Search for an employee
    void searchEmployee() {
        int id;
        cout << "Enter Employee ID to search: ";
        cin >> id;
        int index = findEmployeeById(id);
        if (index != -1) {
            const auto& e = employees[index];
            cout << "ID: " << e.id << ", Name: " << e.name << ", Position: " << e.position << ", Salary: " << e.salary << endl;
        } else {
            cout << "Employee not found.\n";
        }
    }

    // Search for an inventory item
    void searchItem() {
        int id;
        cout << "Enter Item ID to search: ";
        cin >> id;
        int index = findItemById(id);
        if (index != -1) {
            const auto& item = inventory[index];
            cout << "ID: " << item.id << ", Name: " << item.name << ", Quantity: " << item.quantity << ", Price: " << item.price << endl;
        } else {
            cout << "Item not found.\n";
        }
    }
};



// MAIN MENU FUNCTION 
void showMenu() {
    cout << "\nChoose an Analysis to Perform:\n";
    cout << "1. Simple Cost-Benefit Analysis (CBA)\n";
    cout << "2. Discounted Cost-Benefit Analysis\n";
    cout << "3. Break-Even Point Analysis\n";
    cout << "4. Profit Forecasting\n";
    cout << "5. Business Cycle Analysis\n";
    cout << "6. Exit\n";
    cout << "Enter your choice: ";
}

// Main function
int main() {
    int choice;
    do {
        showMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            costBenefitAnalysis();

            break;

        case 2:
            discountedCBA();

            break;

        case 3: {
            int quanity;
            vector<double> price, total_FC, variable_cost, sales_mix;
            breakevenPT(price, variable_cost, sales_mix);

            break;
        }
        case 4: {
        int n;
        cout<< "Enter the number of data points: ";
        cin>> n; 
        vector<double> quantity(n), selling_price(n), cost_price(n), profit(n);

        cout<<"Enter the quantity, selling price & cost price for each data point:\n";
        for(int i=0; i<n; ++i){
            cout<< "Data Point "<< i+1<<": "<<endl;
            cout<< "Quantity: ";
            cin>> quantity[i];
            cout<< "Selling Price: ";
            cin>> selling_price[i];
            cout<< "Cost Price: ";
            cin>> cost_price[i];
            cout<< "Profit: "<< selling_price[i]-cost_price[i]<<endl; 
            }
            double slope, intercept;
            vector<double> total_sales(n);
            forecasting(quantity, selling_price, cost_price, slope, intercept); 

            double predictQ;
            cout << "Enter a quantity to predict the profit: ";
            cin >> predictQ;

            double predictedProfit = predictprofit(predictQ, slope, intercept);
            cout << "Predicted Profit for Quantity " << predictQ<< ": " << predictedProfit << "\n";


            break;
        }
        case 5:
            businesscycle();

            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid option. Try again.\n";
            break;
        }
    } while (choice != 6);

    return 0;
}
