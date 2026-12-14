#include <string>
#include <stdexcept>
#include "order.h"
#include <regex>

using namespace std;

//private

//public
Order::Order(int orderId, int productID, int quantityOrdered, int quantityComplete, string priorityLevel, string orderStatus, string& stationID, string dueDate)
{
	setOrderID(orderId);
	setProductID(productID);
	setQuantityOrdered(quantityOrdered);
	setQuantityComplete(quantityComplete);
	setPriorityLevel(priorityLevel);
	setOrderStatus(orderStatus);
	setStationID(stationID);
	setDueDate(dueDate);
}

void Order::setOrderID(const int& orderID)
{
	if(orderID >= 0)
	{
		OrderID = orderID;
	}
	else
	{
		throw invalid_argument("OrderID must be greater or than equal to 0");
	}
}

void Order::setProductID(const int& productID)
{
	if(productID >= 0)
	{
		ProductID = productID;
	}
	else
	{
		throw invalid_argument("ProductID must be greater than or equal to 0");
	}
}

void Order::setQuantityOrdered(const int& quantity)
{
	if(quantity > 0)
	{
		QuantityOrdered = quantity;
	}
	else
	{
		throw invalid_argument("Quantity Ordered must be greater than 0");
	}
}

void Order::setQuantityComplete(const int& quantity)
{
	if(quantity >= 0)
		QuantityComplete = quantity;
	else
		throw invalid_argument("Quanity Complete cannot be less than 0");
}

void Order::setPriorityLevel(const string& level)
{
	if(level == "Low" || level == "Medium" || level == "High")
		PriorityLevel = level;
	else
		throw invalid_argument("Priority Level must be 'Low', 'Medium', or 'High'");
}

void Order::setOrderStatus(const string& status)
{
	if(status == "Pending" || status == "In Progress" || status == "Complete" || status == "Cancelled" || status == "On Hold")
		OrderStatus = status;
	else
	{
		throw invalid_argument("Order Status must be 'Pending', 'In Progress', 'On Hold', 'Complete', or 'Cancelled'");
	}
}

void Order::setStationID(const string& stationID)
{
        regex pattern("^WS-\\d{3}$");

        if(regex_match(stationID, pattern) || stationID == "N/A")
        {
                if(stationID == "WS-000")
                        throw invalid_argument("Station ID cannot be WS-000.\n");
                else
                    	StationID = stationID;
        }
	else
            	throw invalid_argument("Station ID must be in the following format: 'WS-###'.\n");
}

void Order::setDueDate(const string& dateStr)
{
	//MM/DD/YYYY
	//this makes my head hurt to read and i regret looking at it for as long as I did
	//https://stackoverflow.com/questions/15491894/regex-to-validate-date-formats-dd-mm-yyyy-dd-mm-yyyy-dd-mm-yyyy-dd-mmm-yyyy
	regex pattern("^(0[1-9]|1[0-2])/(0[1-9]|[12][0-9]|3[01])/\\d{4}$");

	if(regex_match(dateStr, pattern))
		DueDate = dateStr;
	else
		throw invalid_argument("Due Date must be in 'MM/DD/YYYY' format");
}
