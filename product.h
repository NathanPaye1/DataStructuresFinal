#pragma once
#ifndef PAYE_PRODUCT_H
#define PAYE_PRODUCT_H

#include <string>

class Product
{
	private:
               	int ProductID;
                std::string ProductName;
                std::string ProductCategory;
                int MinutesPerUnit;
                double CostPerUnit;

	public:
		Product(int productID, const std::string& productName, const std::string& productCategory, int minutesPerUnit, double costPerUnit);

		int getProductID() const {return ProductID;};
		void setProductID(int);

		std::string getProductName() const {return ProductName;};
		void setProductName(const std::string&);

		std::string getProductCategory() const {return ProductCategory;};
		void setProductCategory(const std::string&);

		int getMinutesPerUnit() const {return MinutesPerUnit;};
		void setMinutesPerUnit(int);

		double getCostPerUnit() const {return CostPerUnit;};
		void setCostPerUnit(double);
};

#endif
