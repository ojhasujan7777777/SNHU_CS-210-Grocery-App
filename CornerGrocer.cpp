#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "GroceryItem.h"

using namespace std;

const string INPUT_FILE = "Input_File.txt";
const string BACKUP_FILE = "frequency.dat";
const string FIND_OPTION = "1";
const string LIST_OPTION = "2";
const string HISTOGRAM_OPTION = "3";
const string EXIT_OPTION = "4";

//Loads recent perchases and compares each grocery item.
//@param items - vector that stores the updated grocery items
//@returns - true if the file is successfully read
//@throws- none thrown diretly

bool readItems(vector <GroceryItem>& items)
{
	ifstream inputFile;
	string itemName;
	vector<GroceryItem> newItems;
	inputFile.open(INPUT_FILE);

	if (!inputFile.is_open())
	{
		cout << "Unable to open " << INPUT_FILE << endl;
		return false;
	}

	inputFile >> itemName;
	while (!inputFile.fail())
	{
		bool matched = false;

		//Compare the name with each stored grocery product.
		unsigned int i;
		for ( i = 0; i < newItems.size(); ++i)
		{
			if (newItems.at(i).getName() == itemName)
			{
				newItems.at(i).addItem();
				matched = true;
			}
		}
		if (!matched)
		{
			GroceryItem item(itemName);
			newItems.push_back(item);
		}
		inputFile >> itemName;
	}

	if (!inputFile.eof())
	{
		cout << "Unable to finish reading the input file." << endl;
		return false;
	}

	inputFile.close();
	//Upgrade the stored totals only after the file is read withot errors
	items = newItems;
	return true;
}

//stores the maximum grocery totals in the backup file
//@param items -grocery items to back up
//@returns - true is the backup is saved successfully
//@throws- none thrown directly

bool writeBackup(const vector<GroceryItem>& items)
{
	ofstream backupFile;
	backupFile.open(BACKUP_FILE);

	if (!backupFile.is_open())
	{
		cout << "Opening unsuccessful" << BACKUP_FILE << endl;
		return false;
	}

	unsigned int i;
	for (i = 0; i < items.size(); ++i)
	{
		string itemName = items.at(i).getName();
		int quantity = items.at(i).getQuantity();
		backupFile << itemName << " " << quantity << endl;
	}

	backupFile.close();

	if (backupFile.fail())
	{
		cout << " Unsuccessful to write the backup file" << endl;
		return false;
	}

	return true;
}

//displays available menus
//@returns- none
void displayMenu() {
	cout << "\n*****--- CORNER GROCER ---*****" << endl;
	cout << FIND_OPTION << " Find an item" << endl;
	cout << LIST_OPTION << " list all frequencies" << endl;
	cout << HISTOGRAM_OPTION << " Show Histogram " << endl;
	cout << EXIT_OPTION << " Exit" << endl;
	cout << "ENTER YOUR CHOICE: ";
}

//Calcultes the total purchase for selected item
//@param items- stored items
//@param itemName- grocery name to look up for an item
//@returns- quantity if amtched or zero if not matched
//@throws - none
int getFrequency(const vector<GroceryItem>& items, string itemName)
{
	unsigned int i;
	for ( int i = 0; i < items.size(); ++i)
	{
		if (items.at(i).getName() == itemName)
		{
			return items.at(i).getQuantity();
		}
	}
	return 0;
}

// Lists each grocery name with its purchase total.
//@param items - stored grocery items
//@returns - none
//@throws - none 
void listFrequencies(const vector<GroceryItem>&items)
{
	for (int i = 0; i < items.size(); ++i)
	{
		string itemName = items.at(i).getName();
		int quantity = items.at(i).getQuantity();
		cout << itemName << " " << quantity << endl;
	}
}

//Lists each name of the grocery with its total purchase
//@param items - stored items
//@returns- none 
//@throws - none
void displayHistogram(const vector<GroceryItem>& items) {
	unsigned int i;
	for (i = 0; i < items.size(); ++i)
	{
		string itemName = items.at(i).getName();
		int quantity = items.at(i).getQuantity();
		cout << itemName << "";

		for (int j = 0; j < quantity; ++j)
		{
			cout << '*';
		}
		cout << endl;
	}
}

//Controls menu choices and reloads grocery data before each report
//@returns - 0 for successful exit, 1 if initialization fails
//@throws - none
int main() {
	vector<GroceryItem> items;
	string choice;
	string itemName;

	if (!readItems(items))
	{
		return 1;
	}

	if (!writeBackup(items))
	{
		return 1;
	}

	displayMenu();
	getline(cin, choice);

	while (!cin.fail() && choice != EXIT_OPTION)
	{
		if (choice == FIND_OPTION) {
			cout << "Enter the grocery item Name:";
			getline(cin, itemName);

			if (cin.fail() == false)
			{
				if (readItems(items))
				{
					if (writeBackup(items))
					{
						int quantity = getFrequency(items, itemName);
						cout << itemName << "" << quantity << endl;
					}
				}
			}
		}
		else if (choice == LIST_OPTION) {
			if (readItems(items)) {
				if (writeBackup(items))
				{
					listFrequencies(items);
				}
			}
		}
		else if (choice == HISTOGRAM_OPTION)
		{
			if (readItems(items))
			{
				if (writeBackup(items))
				{
					displayHistogram(items);
				}
			}
		}
		else
		{
			cout << "Invalid choice. Please enter choice options 1, 2, 3 or 4" << endl;
		}
		if (cin.fail() == false)
		{
			displayMenu();
			getline(cin, choice);
		}
	}
	cout << "Program Ends. GoodBye!!" << endl;
	return 0;

}