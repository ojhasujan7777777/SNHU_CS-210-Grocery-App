#include "GroceryItem.h"

GroceryItem::GroceryItem(string itemName)
{
	name = itemName;
	quantity = 1;
}
string GroceryItem::getName() const
{
	return name;
}

int GroceryItem::getQuantity() const
{
	return quantity;
}

void GroceryItem::addItem() 
{
	++quantity;
}