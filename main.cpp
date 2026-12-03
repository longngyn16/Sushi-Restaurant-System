#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <limits>
#include <cctype>
using namespace std;

const int SIZE = 6;

// Display all menu items and prices.
void displayMenu(const string items[], const double prices[], int size)
{
    cout << "\n===== SUSHI RESTAURANT MENU =====\n";
    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << ". " << items[i] << " - $"
             << fixed << setprecision(2) << prices[i] << endl;
    }
}

// Search menu items by name (case-insensitive).
int searchItem(const string items[], int size, string searchName)
{
    for (int i = 0; i < (int)searchName.length(); i++)
        searchName[i] = (char)tolower((unsigned char)searchName[i]);

    for (int i = 0; i < size; i++)
    {
        string currentName = items[i];
        for (int j = 0; j < (int)currentName.length(); j++)
            currentName[j] = (char)tolower((unsigned char)currentName[j]);

        if (currentName == searchName)
            return i;
    }
    return -1;
}

// Read and validate an integer within a range.
int getInteger(const string prompt, int minimum, int maximum)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail())
        {
            cout << "Please enter a whole number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else if (value < minimum || value > maximum)
        {
            cout << "Please enter a number from " << minimum
                 << " to " << maximum << ".\n";
        }
        else
        {
            return value;
        }
    }
}

// Add quantities to the current order.
void placeOrder(const string items[], int quantities[], int size)
{
    for (int i = 0; i < size; i++)
    {
        int quantity = getInteger("Quantity for " + items[i] + " (0-100): ", 0, 100);
        quantities[i] += quantity;
    }
    cout << "Order added successfully.\n";
}

// Calculate the order total.
double calculateTotal(const double prices[], const int quantities[], int size)
{
    double total = 0.0;
    for (int i = 0; i < size; i++)
        total += prices[i] * quantities[i];
    return total;
}

// Print the receipt on screen.
void displayReceipt(const string items[], const double prices[],
                    const int quantities[], int size, double total)
{
    cout << "\n===== SUSHI RESTAURANT RECEIPT =====\n";
    for (int i = 0; i < size; i++)
    {
        if (quantities[i] > 0)
            cout << items[i] << " x " << quantities[i] << " = $"
                 << fixed << setprecision(2) << prices[i] * quantities[i] << endl;
    }
    cout << "------------------------------------\n";
    cout << "Total: $" << fixed << setprecision(2) << total << endl;
    cout << "Thank you for visiting!\n";
}

// Save the receipt in a text file.
void saveReceipt(const string items[], const double prices[],
                 const int quantities[], int size, double total)
{
    ofstream outFile("receipt.txt");
    if (!outFile)
    {
        cout << "Could not create receipt.txt.\n";
        return;
    }

    outFile << "SUSHI RESTAURANT RECEIPT\n";
    for (int i = 0; i < size; i++)
    {
        if (quantities[i] > 0)
            outFile << items[i] << " x " << quantities[i] << " = $"
                    << fixed << setprecision(2) << prices[i] * quantities[i] << '\n';
    }
    outFile << "Total: $" << fixed << setprecision(2) << total << '\n';
    outFile << "Thank you for visiting!\n";
    outFile.close();
    cout << "Receipt saved to receipt.txt.\n";
}

int main()
{
    const string items[SIZE] = {
        "California Roll", "Salmon Roll", "Tuna Nigiri",
        "Salmon Sashimi", "Shrimp Tempura", "Miso Soup"
    };
    const double prices[SIZE] = {8.99, 9.99, 6.99, 12.99, 10.99, 3.99};
    int quantities[SIZE] = {0, 0, 0, 0, 0, 0};

    int choice = 0;
    bool hasOrder = false;

    cout << "====================================\n";
    cout << "   WELCOME TO SUSHI RESTAURANT!\n";
    cout << "====================================\n";

    do
    {
        cout << "\n1. View Menu\n";
        cout << "2. Search for a Menu Item\n";
        cout << "3. Place an Order\n";
        cout << "4. Checkout and Exit\n";

        choice = getInteger("Enter your choice (1-4): ", 1, 4);

        switch (choice)
        {
            case 1:
                displayMenu(items, prices, SIZE);
                break;

            case 2:
            {
                string searchName;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter exact item name (example: Salmon Roll): ";
                getline(cin, searchName);

                int result = searchItem(items, SIZE, searchName);
                if (result != -1)
                    cout << "Found: " << items[result] << " - $"
                         << fixed << setprecision(2) << prices[result] << endl;
                else
                    cout << "Item not found. Check the spelling and try again.\n";
                break;
            }

            case 3:
                displayMenu(items, prices, SIZE);
                placeOrder(items, quantities, SIZE);
                hasOrder = true;
                break;

            case 4:
                cout << "Checking out...\n";
                break;
        }
    } while (choice != 4);

    if (hasOrder)
    {
        double total = calculateTotal(prices, quantities, SIZE);
        displayReceipt(items, prices, quantities, SIZE, total);
        saveReceipt(items, prices, quantities, SIZE, total);
    }
    else
    {
        cout << "No order was placed.\n";
    }

    return 0;
}
