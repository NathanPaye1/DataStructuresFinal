#pragma once
#ifndef PAYE_ORDER_H
#define PAYE_ORDER_H

#include <string>

class Order
{
	private:
		int OrderID;
		int ProductID;
		int QuantityOrdered;
		int QuantityComplete;
		std::string PriorityLevel;
		std::string OrderStatus;
		std::string StationID;
		//should probably use a date object
		std::string DueDate;

	public:

		Order(int orderId, int productID, int quantityOrdered, int quantityComplete, std::string priorityLevel, std::string orderStatus, std::string& stationID, std::string DueDate);

		int getOrderID() const {return OrderID;};
		void setOrderID(const int&);

		int getProductID() const {return ProductID;};
		void setProductID(const int&);

		int getQuantityOrdered() const {return QuantityOrdered;};
		void setQuantityOrdered(const int&);

		int getQuantityComplete() const {return QuantityComplete;};
		void setQuantityComplete(const int&);

		std::string getPriorityLevel() const {return PriorityLevel;};
		void setPriorityLevel(const std::string&);

		std::string getOrderStatus() const {return OrderStatus;};
		void setOrderStatus(const std::string&);

		std::string getStationID() const {return StationID;};
		void setStationID(const std::string&);

		std::string getDueDate() const {return DueDate;};
		void setDueDate(const std::string&);
};

#endif
