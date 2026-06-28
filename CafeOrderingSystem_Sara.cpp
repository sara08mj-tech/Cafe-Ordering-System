// Sara Moayed Al-Julaih
#include<iostream>
#include<string>
using namespace std;

struct Order {
    string name;
    double price;
};
char MainMenu() {
    char ch;
    cout << "\n\t>> Please choose a task :" << endl;
    cout << "\t1. Show Menu " << endl;
    cout << "\t2. Add Order " << endl;
    cout << "\t3. Remove Order" << endl;
    cout << "\t4. View Current Orders" << endl;
    cout << "\t5. Calculate Total Bill " << endl;
    cout << "\t6. Search for dish " << endl;
    cout << "\t7. Exit" << endl;
    cout << "\t>> ";
    cin >> ch;
    return ch;
}
void CafeMenu(string caffMenu[], double caffprice[]) {
    cout << "----------------- Drinks Menu -----------------" << endl;
    cout << "   Drink\t\tPrice";
    for (int i = 0; i < 5; i++) {
        cout << "\n   " << caffMenu[i] << "\t\t" << caffprice[i];
    }
    cout << "\n-------------------------------------------------" << endl << endl;
    cout << "----------------- Dessert Menu -----------------" << endl;
    cout << "   Dessert\t\tPrice";
    for (int i = 5; i < 10; i++) {
        cout << "\n   " << caffMenu[i] << "\t\t" << caffprice[i];
    }
    cout << "\n-------------------------------------------------" << endl << endl;
}

void viewCurrentOrder(Order currentOrders[], int orderCount) {
    if (orderCount == 0) {
        cout << "\n\t>> No orders placed yet." << endl;
    }
    else {
        cout << "\n----------------- Current Orders -----------------" << endl;
        for (int i = 0; i < orderCount; i++) {
            // Accessing struct members using dot operator
            cout << i + 1 << ". " << currentOrders[i].name << " \t" << currentOrders[i].price << endl;
        }
        cout << "--------------------------------------------------" << endl;
    }
}

void SearchForDish(string* caffMenu, double* caffprice) {
    string search;
    cout << "Enter dish name to search: ";
    cin.ignore();
    getline(cin, search);

    int found = -1;
   
    for (int i = 0; i < 10; i++) {
        if (*(caffMenu + i) == search) {
            found = i;
            break;
        }
    }

    if (found != -1) {
        cout << "\nFound: " << *(caffMenu + found) << "\tPrice: " << *(caffprice + found) << endl;
    }
    else {
        cout << "Dish not found!" << endl;
    }
}
void addOrder(string caffMenu[], Order currentOrders[], double caffprice[], double& currentPrice, int& orderCount) {
sara:
    string add;
    string var;
    int find = -1;
    cout << "\n\t>> Enter the name of the dish/drink to add: ";
    cin.ignore();
    getline(cin, add);
    for (int i = 0; i < 10; i++) {
        if (caffMenu[i] == add) {
            var = add;
            find = i;
            break;
        }
    }
    if (find != -1) {
        currentOrders[orderCount].name = var;
        currentOrders[orderCount].price = caffprice[find];
        
        currentPrice += caffprice[find];
        orderCount++;
        cout << "\tOrder added successfuly!" << endl;
    }
    else
    {
        cout << "\tError: Invalid input!!" << endl;
        goto sara;
    }
}

void removeOrder(const string caffMenu[], const double caffprice[], Order currentOrders[], double& currentPrice, int& orderCount) {
    if (orderCount == 0) {
        cout << "\n\t>> There are no orders to remove!!." << endl;
        return;
    }

    string removeDish;
    int foundIndex = -1;

    cout << "\n\t>> Enter the name of the dish/drink to remove: ";
    cin.ignore();
    getline(cin, removeDish);

    for (int i = 0; i < orderCount; i++) {
        if (currentOrders[i].name == removeDish) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1) {
        currentPrice -= currentOrders[foundIndex].price;

        for (int i = foundIndex; i < orderCount - 1; i++) {
            currentOrders[i] = currentOrders[i + 1];
        }

        orderCount--;

        cout << "\n\t>> '" << removeDish << "' removed successfully!" << endl;
    }
    else {
        cout << "\n\tError: '" << removeDish << "' not found in current orders." << endl;
    }
}

double totalbill(double currentPrice){
	double tax, discount, total;
	
	 tax = currentPrice * 0.15;
	 
	if (currentPrice > 100) {
	 discount = tax * 0.10;
} else
 discount = 0.0;

	total = currentPrice + tax - discount;
	
	return total;
}


int main() {
    double currentPrice = 0;
    int orderCount = 0;
    
    Order currentOrders[20];
    
    string caffMenu[10] = { "Latte" , "Cappuccino" , "Spanish Latte" , "Hot Chocolate" , "Iced Americano" , "Cheesecake" , "Chocolate Cake" , "Brownies" , "Ice cream" , "Waffle" };
    double caffprice[10] = { 16 , 18 , 20 , 14 , 12 , 15 , 18 , 12 , 10 , 20 };
    
    cout << "----------------------------------------------------" << endl;
    cout << "\t\tWelcom to S Cafe " << endl;
    cout << "----------------------------------------------------" << endl;
    char ch;

    do {
    	cout<<endl;
        char ch = MainMenu();

        switch (ch)
        {
        case '1':
            CafeMenu(caffMenu, caffprice);
            break;
        case '2':
            addOrder(caffMenu, currentOrders, caffprice, currentPrice, orderCount);
            cout << "\tcurrent price : " << currentPrice;
            cout << "\n\tcurrent order :  ";
            for (int i = 0; i < orderCount; i++) {
                cout << currentOrders[i].name << "  ";
            }
            break;
        case '3':
            removeOrder(caffMenu, caffprice, currentOrders, currentPrice, orderCount);
            cout << "\tcurrent price : " << currentPrice;
            cout << "\n\tcurrent order :  ";
            for (int i = 0; i < orderCount; i++) {
                cout << currentOrders[i].name << "  ";
            }
            break;
        case '4':
            viewCurrentOrder(currentOrders, orderCount);
            break;
        case '5':
             cout << "The Bill before tax and discount: " << currentPrice << endl;
             cout << "The total bill inculding tax and discount: " << totalbill(currentPrice) << endl;
            break;
        case '6':
            SearchForDish(caffMenu, caffprice);
            break;
        case '7':
            cout << "Thank you for visiting S caf :) ! ";
            return 0;
            break;
        default:
            cout << "\n\tError: Invalid choice!!\n\n";
        }

    } while (ch != '7');

    return 0;
}
