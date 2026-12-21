#ifndef GROCERY_ITEM_H
#define GROCERY_ITEM_H

#include <string>
using namespace std;

class GroceryItem 
{
public:
	//Initiates a grocery item with one purchase
	//@param itemName- grocery name
	//returns - none
	GroceryItem(string itemName);

	//Gives the stored grocery name
	//@returns - item name
	string getName() const;

	//Gives the total purchase
	//@returns- purchase total
	int getQuantity() const;

	//Adds one purchase to the total
	//@returns - none
	void addItem();

private:
	string name;
	int quantity;
};
#endif
