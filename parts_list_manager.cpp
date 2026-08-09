/*
This parts list manager will be practice for me.
To create a full on part system for electronics parts that can be 
deleted with an ID, use to calculate the values of actual parts 
either from Digikey, Micron, AMD, or more.

*/

#include <iostream>
#include <vector>
#include <cctype>
#include <string>
#include <algorithm>
#include <fstream>


using namespace std;


class electronics
{
    public:

        electronics(); //default constructor
        electronics(int, string, string, string, double, int); //explicit value constructor

        void setID(int);
        void setProductType(string);
        void setPartType(string);
        void setManufacturer(string);
        void setPrice(double);
        void setQuantity(int);

        int getID() const;
        string getProductType() const;
        string getPartType() const;
        string getManufacturer() const;
        double getPrice() const;
        int getQuantity() const;


    private:
        int id;
        string productType;
        string partType;
        string manufacturer;
        double price;
        int quantity;

};

electronics::electronics()
{
    id = 0;
    productType = "";
    partType = "";
    manufacturer = "";
    price = 0.00;
    quantity = 0;

}

electronics::electronics(int newId, string newProductType, string newPartType, string newManufacturer, double p, int q)
{
    id = newId;
    productType = newProductType;
    partType = newPartType;
    manufacturer = newManufacturer;
    price = p;
    quantity = q;
    
}

void electronics::setID(int newId)
{
    id = newId;
}

void electronics::setProductType(string newProductType)
{
    productType = newProductType;
}

void electronics::setPartType(string newPartType)
{
    partType = newPartType;
}

void electronics::setManufacturer(string newManufacturer)
{
    manufacturer = newManufacturer;
}

void electronics::setPrice(double p)
{
    price = p;
}

void electronics::setQuantity(int q)
{
    quantity = q;
}

int electronics::getID() const
{
    return id;
}

string electronics::getProductType() const
{
    return productType;
}

string electronics::getPartType() const
{
    return partType;
}

string electronics::getManufacturer() const
{
    return manufacturer;
}

double electronics::getPrice() const
{
    return price;
}

int electronics::getQuantity() const
{
    return quantity;
}

void addParts(vector<electronics>& inventory);

void displayParts(const vector<electronics>& inventory);

void selectOptions(vector<electronics>& inventory);

void deleteID(vector<electronics>& inventory);

void reloadList(vector<electronics>& inventory);

int main()
{
    vector<electronics> inventory;

    reloadList(inventory);

    selectOptions(inventory);

    return 0;
}

//Function definitions

void addParts(vector<electronics>& inventory)
{
    int input1;
    string input2;
    double input3;
    char exit;


    ofstream file("parts_list.txt", ios::app);

    do{
    electronics part;

    cout << "What is the ID number: " << endl;

    do
    {
        cin >> input1;

        if(input1 <= 0)
        {
            cout << "ID must be greater then 0. Try again: ";
        }
        else if(idExists(inventory, input1))
        {
            cout << "That ID is already being used. Enter another ID: ";
        }
    }while (input1 <= 0 || idExists(inventory, input1));

    part.setID(input1);

    cout << "What is the product name: " << endl;

    cin.ignore();
    getline(cin, input2);

    part.setProductType(input2);

    cout << "What is the part number: " << endl;

    cin >> input2;

    part.setPartType(input2);

    cout << "What is the company name: " << endl;

    cin.ignore();
    getline(cin, input2);

    part.setManufacturer(input2);

    cout << "What is the price per item: " << endl;

    cin >> input3;

    part.setPrice(input3);

    cout << "How much would you like to purchase of this item: " << endl;

    cin >> input1;

    part.setQuantity(input1);

    file << part.getID() << endl;
    file << part.getProductType() << endl;
    file << part.getPartType() << endl;
    file << part.getManufacturer() << endl;
    file << part.getPrice() << endl;
    file << part.getQuantity() << endl
    ;

    inventory.push_back(part);


    cout << "Would you like to add another part to the list?\n(Enter Q or q to exit.) " << endl;
    cin >> exit;
    
    }while(exit != 'Q' && exit != 'q');

     file.close();
}

void displayParts(const vector<electronics>& inventory)
{
    
    for(int i = 0; i < inventory.size(); i++)
    {
        cout << "ID: " << inventory[i].getID() << endl;
        cout << "Product: " << inventory[i].getProductType() << endl;
        cout << "Part Number: " << inventory[i].getPartType() << endl;
        cout << "Company: " << inventory[i].getManufacturer() << endl;
        cout << "Price: " << inventory[i].getPrice() << endl;
        cout << "Quantity: " << inventory[i].getQuantity() << "\n\n";
    }
}

void deleteID(vector<electronics>& inventory)
{
    int deleteID;
    cout << "Which part would you like to delete(Enter by ID)" << endl;
    cin >> deleteID;

    for(int i = 0; i < inventory.size(); i++)
    {
        if(inventory[i].getID() == deleteID)
        {
            inventory.erase(inventory.begin() + i);

            //Rewrite the file with the updated vector
            ofstream file("parts_list.txt");

            for(int j = 0; j < inventory.size(); j++)
            {
                file << inventory[j].getID() << ',';
                file << inventory[j].getProductType() << ',';
                file << inventory[j].getPartType() << ',';
                file << inventory[j].getManufacturer() << ',';
                file << inventory[j].getPrice() << ',';
                file << inventory[j].getQuantity() << ',';
            }

            file.close();

            cout << "Part deleted successfully." << endl;
            return;
        }
    }
    cout << "Part with that ID was not found." << endl;

}


//To reload the list you must call upon the fstream preprocessor directive.
//create a for loop to reload everything within the list and then to 
// be able to display accordingly by ID value
void reloadList(vector<electronics>& inventory)
{
    ifstream infile("parts_list.txt");

    if(!infile)
    {
        cout << "Could not open parts_list.txt" << endl;
        return;
    }

    //Prevent duplicate parts if reload is called more than once
    inventory.clear();

    //getline reads strings, so I will seperate it with a comman to then read the string 
    // and stop when a comma character arrives
    string idString;
    string productType;
    string partType;
    string manufacturer;
    string priceString;
    string quantityString;

    while(getline(infile, idString, ',') && getline(infile, productType, ',') && getline(infile, partType, ',') && getline(infile, manufacturer, ',') && getline(infile, priceString,',') && getline(infile, quantityString))
    {
        int id = stoi(idString);
        double price = stod(priceString);
        int quantity = stoi(quantityString);

        electronics part(id, productType, partType, manufacturer, price, quantity);

        inventory.push_back(part);
    }

    infile.close();

    cout << inventory.size() << " parts loaded " << endl;


}

bool idExists(const vector<electronics>& inventory, int id)
{
    for(const electronics& part : inventory)
    {
        if(part.getID() == id)
        {
            return true;
        }
    }
    return false;
}


void selectOptions(vector<electronics>& inventory)
{
    int choice;
    do{
    cout << "-----------Parts Manager------------"<< "\n\n";
    cout <<"1. Add part" << endl;
    cout <<"2. Display parts" << endl;
    cout <<"3. Delete part by ID" << endl;
    cout << "4. Exit\n\n";
    cout << "-----------Select your choice-------------" << endl;

    cin >> choice;

    if(choice == 1)
    {
        addParts(inventory);
    }
    else if(choice == 2)
    {
        displayParts(inventory);
    }
    else if(choice == 3)
    {
        deleteID(inventory);
    }
    else if(choice == 4)
    {
        cout << "See you next time!" << endl;
    }
    else{
        cout << "Invalid choice." << endl;

    }

}while(choice != 4);


}
