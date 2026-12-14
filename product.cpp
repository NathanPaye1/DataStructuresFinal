#include <string>
#include <stdexcept>
#include "product.h"
#include <cmath>

using namespace std;

Product::Product(int productID, const std::string& productName, const std::string& productCategory, int minutesPerUnit, double costPerUnit)
{
	setProductID(productID);
	setProductName(productName);
	setProductCategory(productCategory);
	setMinutesPerUnit(minutesPerUnit);
	setCostPerUnit(costPerUnit);
}

void Product::setProductID(int productID)
{
	if(productID >= 0)
		ProductID = productID;
	else
		throw invalid_argument("Product ID must be greater then or equal to 0.\n");
}

void Product::setProductName(const string& productName)
{
	if(productName.size() >= 3) // arbitrary
		ProductName = productName;
	else
		throw invalid_argument("Product Name must be longer than 2 letters.\n");
}

void Product::setProductCategory(const string& productCategory)
{
	if(productCategory.size() >= 3) //also arbitrary
		ProductCategory = productCategory;
	else
		throw invalid_argument("Product Category must be longer than 2 letters.\n");
}

void Product::setMinutesPerUnit(int minutes)
{
	if(minutes > 0)
		MinutesPerUnit = minutes;
	else
		throw invalid_argument("Minutes per Unit must be greater than 0");
}

void Product::setCostPerUnit(double cost)
{
	if(cost > 0)
	{
		CostPerUnit = ceil(cost * 100) / 100; // round up with money
	}
	else
		throw invalid_argument("Cost per Unit must be greater than 0");
}
