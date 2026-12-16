#include <vector>
#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <regex>

#include "order.h"
#include "product.h"
#include "station.h"

using namespace std;

vector<Order> loadOrders(const string& filename)
{
	vector<Order> orders;

	ifstream in(filename);
	if(!in)
		throw runtime_error("Could not open file for reading: " + filename);

	string line;
	while(getline(in, line))
	{
		//manual edits to the txt file sometimes leave \r at the end of the file, so this just stops that
		if (!line.empty() && line.back() == '\r')
            		line.pop_back();

		if(line.empty())
			continue;

		stringstream ss(line);

		int orderID;
		int productID;
		int quantityOrdered;
		int quantityComplete;
		string priorityLevel;
		string orderStatus;
		string stationID;
		string dueDate;

		ss >> orderID >> productID >> quantityOrdered >> quantityComplete;
		ss.ignore(1, '\t');
		getline(ss, priorityLevel, '\t');
		getline(ss, orderStatus, '\t');
		getline(ss, stationID, '\t');
		getline(ss, dueDate); // defaults to the \n

		orders.push_back(Order(orderID, productID, quantityOrdered, quantityComplete, priorityLevel, orderStatus, stationID, dueDate));
	}
	in.close();
	return orders;
}
void saveOrders(const string& filename, const vector<Order>& orders)
{
	ofstream out(filename);
	if (!out)
		throw runtime_error("Could not open file for writing: " + filename);

    	for (const Order& order : orders)
    	{
        	out << order.getOrderID() << '\t'
            	    << order.getProductID() << '\t'
		    << order.getQuantityOrdered() << '\t'
            	    << order.getQuantityComplete() << '\t'
            	    << order.getPriorityLevel() << '\t'
            	    << order.getOrderStatus() << '\t'
            	    << order.getStationID() << '\t'
            	    << order.getDueDate() << '\n';
    	}
	out.close();
}

map<int, Product> loadProducts(const string& filename)
{
	map<int, Product> products;

        ifstream in(filename);
        if(!in)
               	throw runtime_error("Could not open file for reading: " + filename);

        string line;
        while(getline(in, line))
        {
                //manual edits to the txt file sometimes leave \r at the end of the file, so this just stops that
                if (!line.empty() && line.back() == '\r')
                        line.pop_back();

                if(line.empty())
                        continue;

                stringstream ss(line);

                int productID;
		string productName;
		string productCategory;
		int minutesPerUnit;
		double costPerUnit;

                ss >> productID;
                ss.ignore(1, '\t');
                getline(ss, productName, '\t');
                getline(ss, productCategory, '\t');
                ss >> minutesPerUnit >> costPerUnit;

                products.insert_or_assign(productID, Product(productID, productName, productCategory, minutesPerUnit, costPerUnit));
        }
        in.close();
        return products;

}
void saveProducts(const string& filename, const map<int, Product>& products)
{
    	ofstream out(filename);
    	if (!out)
        	throw runtime_error("Could not open file for writing: " + filename);

	for_each(products.begin(), products.end(), [&out] (const auto& p)
	{
		const Product& product = p.second;
	     	out << product.getProductID() << '\t'
            	    << product.getProductName() << '\t'
            	    << product.getProductCategory() << '\t'
            	    << product.getMinutesPerUnit() << '\t'
            	    << product.getCostPerUnit() << '\n';
	});
    	out.close();
}

map<string, Station> loadStations(const string& filename)
{
        map<string, Station> stations;

        ifstream in(filename);
        if(!in)
               	throw runtime_error("Could not open file for reading: " + filename);

        string line;
        while(getline(in, line))
        {
                //manual edits to the txt file sometimes leave \r at the end of the file, so this just stops that
                //could've been why the championship counter was failing?
                if (!line.empty() && line.back() == '\r')
                        line.pop_back();

                if(line.empty())
                        continue;

                stringstream ss(line);

		string stationID;
		string stationName;
		string department;
		string status;

                getline(ss, stationID, '\t');
                getline(ss, stationName, '\t');
                getline(ss, department, '\t');
                getline(ss, status);

                stations.insert_or_assign(stationID, Station(stationID, stationName, department, status));
        }
        in.close();
        return stations;
}
void saveStations(const string& filename, const map<string, Station>& stations)
{
        ofstream out(filename);
        if (!out)
                throw runtime_error("Could not open file for writing: " + filename);

        for_each(stations.begin(), stations.end(), [&out] (const auto& s)
        {
                const Station& station = s.second;
                out << station.getStationID() << '\t'
                    << station.getStationName() << '\t'
                    << station.getDepartment() << '\t'
                    << station.getStatus() << '\n';
        });
        out.close();
}

void displayOrders(const vector<Order>& orders)
{
	if(orders.empty())
	{
		cout << "\nNo orders to display.\n";
		return;
	}

	cout << "\n" << left
		<< setw(10) << "Order ID"
		<< setw(12) << "Product ID"
		<< setw(10) << "Ordered"
		<< setw(10) << "Complete"
		<< setw(10) << "Priority"
		<< setw(14) << "Status"
		<< setw(12) << "Station ID"
		<< setw(12) << "Due Date" << "\n";

	for_each(orders.begin(), orders.end(), [] (const Order& o)
	{
		cout << left
			<< setw(10) << o.getOrderID()
			<< setw(12) << o.getProductID()
			<< setw(10) << o.getQuantityOrdered()
			<< setw(10) << o.getQuantityComplete()
			<< setw(10) << o.getPriorityLevel()
			<< setw(14) << o.getOrderStatus()
			<< setw(12) << o.getStationID()
			<< setw(12) << o.getDueDate() << "\n";
	});
}

void displayProducts(const map<int, Product>& products)
{
        cout << '\n' << left
                << setw(12) << "Product ID"
                << setw(24) << "Product Name"
                << setw(18) << "Category"
                << setw(12) << "Min/Unit"
                << setw(12) << "Cost/Unit" << "\n";

        for_each(products.begin(), products.end(), [] (const auto& pair)
        {
        	const Product& p = pair.second;
                cout << left << fixed
                        << setw(12) << p.getProductID()
                        << setw(24) << p.getProductName()
                        << setw(18) << p.getProductCategory()
                        << setw(12) << p.getMinutesPerUnit()
                        << setprecision(2) << setw(12) << p.getCostPerUnit() << "\n";
        });
}

void displayStations(const map<string, Station>& stations)
{
	cout << '\n' << left
		<< setw(12) << "Station ID"
		<< setw(24) << "Station Name"
		<< setw(16) << "Department"
		<< setw(20) << "Status" << "\n";

        for_each(stations.begin(), stations.end(), [] (const auto& pair)
        {
                const Station& s = pair.second;
                cout << left
                        << setw(12) << s.getStationID()
                        << setw(24) << s.getStationName()
                        << setw(16) << s.getDepartment()
                        << setw(20) << s.getStatus() << "\n";
        });

}

void displayReport(const vector<Order>& orders, const map<int, Product>& products)
{
	int totalO = orders.size();
	int pendingO = 0;
	int inProgressO = 0;
	int onHoldO = 0;
	int completeO = 0;
	int cancelledO = 0;

	pendingO = count_if(orders.begin(), orders.end(),
		[](const Order& o) { return o.getOrderStatus() == "Pending";});

	inProgressO = count_if(orders.begin(), orders.end(),
                [](const Order& o) { return o.getOrderStatus() == "In Progress";});

	onHoldO = count_if(orders.begin(), orders.end(),
                [](const Order& o) { return o.getOrderStatus() == "On Hold";});

        cancelledO = count_if(orders.begin(), orders.end(),
                [](const Order& o) { return o.getOrderStatus() == "Cancelled";});

	completeO = count_if(orders.begin(), orders.end(),
                [](const Order& o) { return o.getOrderStatus() == "Complete";});

        int incHighPriO = count_if(orders.begin(), orders.end(),
        	[](const Order& o) { return o.getPriorityLevel() == "High" && o.getOrderStatus() != "Complete" && o.getOrderStatus() != "Cancelled";});

	int totalUnits = accumulate( orders.begin(), orders.end(), 0,
		[](int sum, const Order& o) { return sum + o.getQuantityComplete();});

	int incompleteUnits = accumulate( orders.begin(), orders.end(), 0,
		[](int sum, const Order& o)
		{
			string status = o.getOrderStatus();
			if(status == "Complete" || status == "Cancelled")
				return sum;
			else
				return sum + o.getQuantityOrdered() - o.getQuantityComplete();
		});

	int activeO = pendingO + inProgressO + onHoldO;

	double totalCostOfActiveO = accumulate(orders.begin(), orders.end(), 0.00,
		[&products](double sum, const Order& o)
		{
			const string& status = o.getOrderStatus();
			if(status == "Complete" || status == "Cancelled")
				return sum;

			auto it = products.find(o.getProductID());
			if(it == products.end())
				return sum;
			else
				return sum + (it->second.getCostPerUnit() * o.getQuantityOrdered());
		});

	int totalUnitsOrdered = accumulate(orders.begin(), orders.end(), 0,
		[](int sum, const Order& o) { return sum + o.getQuantityOrdered();});
	//+/-1
	int avgQuantityOrdered = (totalO > 0) ? totalUnitsOrdered / totalO : 0;

	cout << left << "\n----------Shop Order Report----------\n"
	     << setw(26) << "Total Orders:" << totalO << "\n"
	     << setw(26) << "Active Orders:" << activeO << "\n"
	     << setw(26) << "  Pending Orders:" << pendingO << "\n"
	     << setw(26) << "  In Progress:" << inProgressO << "\n"
	     << setw(26) << "  On Hold:" << onHoldO << "\n"
	     << setw(26) << "Complete Orders:" << completeO << "\n"
	     << setw(26) << "Cancelled Orders:" << cancelledO << "\n"
	     << setw(26) << "Incomplete High Priority:" << incHighPriO << "\n"
	     << setw(26) << "Total Units Ordered:" << totalUnitsOrdered << "\n"
	     << setw(26) << "Total Units Remaining:" << incompleteUnits << "\n"
	     << setw(26) << "Avg Quantity Ordered:" << avgQuantityOrdered << "\n"
	     << fixed << setprecision(2)
	     << setw(26) << "Active Orders Cost:" << totalCostOfActiveO << "\n";
}

void filteredView(const vector<Order>& orders)
{
	cout << "\nSelect a filter Type\n"
	     << "1. Order Status\n"
	     << "2. Priority Level\n"
	     << "3. Product ID\n"
	     << "4. Station ID\n"
	     << "5. Incomplete Orders\n"
	     << "Choice: ";

	     int choice;

	     cin >> choice;

	     while(cin.fail() || choice < 1 || choice > 5)
	     {
	     	cin.clear();
		cin.ignore(100000, '\n');
		cout << "Invalid Choice: ";
		cin >> choice;
	     }
	     cin.ignore(100000, '\n');

	     vector<Order> filteredO;

	     if(choice == 1)
	     {
		string status;
		cout << "\nSelect Order Status\n"
		     << "1. Pending\n"
		     << "2. In Progress\n"
		     << "3. On Hold\n"
		     << "4. Complete\n"
		     << "5. Cancelled\n"
		     << "Choice: ";

		     cin >> choice;

		     while(cin.fail() || choice < 1 || choice > 5)
		     {
			cin.clear();
			cin.ignore(100000, '\n');
			cout << "Invalid Choice: ";
			cin >> choice;
		     }
		     cin.ignore(100000, '\n');

		     switch(choice)
		     {
			case 1:
				status = "Pending";
				break;
			case 2:
				status = "In Progress";
				break;
			case 3:
				status = "On Hold";
				break;
			case 4:
				status = "Complete";
				break;
			case 5:
				status = "Cancelled";
				break;
			default:
				cout << "Invalid Selection\n";
				return;
		     }
			//back inserter is like push_back, but better
		     copy_if(orders.begin(), orders.end(), back_inserter(filteredO),
		     	[&status](const Order& o) {return o.getOrderStatus() == status; });
	     }
	     else if(choice == 2)
	     {
	     	string priority;
		cout << "\nSelect Priority Level\n"
			<< "1. Low\n"
			<< "2. Medium\n"
			<< "3. High\n"
			<< "Choice: ";
			cin >> choice;

			while(cin.fail() || choice < 1 || choice > 3)
			{
				cin.clear();
				cin.ignore(100000, '\n');
				cout << "Invalid Choice: ";
				cin >> choice;
			}
			cin.ignore(100000, '\n');

			switch(choice)
			{
				case 1:
					priority = "Low";
					break;
				case 2:
					priority = "Medium";
					break;
				case 3:
					priority = "High";
					break;
				default:
					cout << "Invalid Selection\n";
                                	return;
			}

			copy_if(orders.begin(), orders.end(), back_inserter(filteredO),
                        	[&priority](const Order& o) {return o.getPriorityLevel() == priority; });
	     }
	     else if(choice == 3)
	     {
		int productID;
		cout << "Enter Product ID: ";
		cin >> productID;

		while(cin.fail())
		{
			cin.clear();
			cin.ignore(100000, '\n');
			cout << "Invalid Product ID: ";
			cin >> productID;
		}
		cin.ignore(100000, '\n');

		copy_if(orders.begin(), orders.end(), back_inserter(filteredO),
			[&productID](const Order& o) {return o.getProductID() == productID;});
	     }
	     else if(choice == 4)
	     {
		string stationID;
		cout << "Enter Station ID: ";
		getline(cin, stationID);

		while(cin.fail() || stationID.empty())
		{
			cin.clear();
			cout << "Invalid Station ID: ";
			getline(cin, stationID);
		}

		copy_if(orders.begin(), orders.end(), back_inserter(filteredO),
			[&stationID](const Order& o) { return o.getStationID() == stationID;});
	     }
	     else if(choice == 5)
	     {
		copy_if(orders.begin(), orders.end(), back_inserter(filteredO),
			[](const Order& o)
			{
				string status = o.getOrderStatus();
				return status != "Complete" && status != "Cancelled";
			});
	     }
	     else
	     {
		cout << "Invalid Selection.\n";
		return;
	     }

	     displayOrders(filteredO);
}

void searchOrder(const vector<Order>& orders)
{
	int orderID;
	cout << "\nEnter Order ID: ";

	cin >> orderID;

	while(cin.fail())
	{
		cin.clear();
		cin.ignore(100000, '\n');
		cout << "Invalid Order ID: ";
		cin >> orderID;
	}
	cin.ignore(100000, '\n');

	auto it = find_if(orders.begin(), orders.end(), [&orderID](const Order& o)
	{
		return o.getOrderID() == orderID;
	});

	if(it == orders.end())
		cout << "Order #" << orderID << " not found.\n";
	else
	{
		const Order o = *it;
		//just reuse the display function to avoid copy pasteing
		//less efficient but faster code wise
		vector<Order> order;

		order.push_back(o);

		displayOrders(order);
	}
}
void createNewOrder(std::vector<Order>& orders, const std::map<int, Product>& products, const std::map<std::string, Station>& stations)
{
	//just where we start
	int nextID = 5001;

	for(const Order& o : orders)
	{
		//in case it isn't sorted by ID
		if(o.getOrderID() >= nextID)
		{
			nextID = o.getOrderID() + 1;
		}
	}

	int productID;

	while(true)
	{
		cout << "Enter Product ID: ";
        	cin >> productID;

		while(cin.fail())
		{
			cin.clear();
			cin.ignore(100000, '\n');
			cout << "Invalid Product ID: ";
			cin >> productID;
		}
		cin.ignore(100000, '\n');

		auto it = find_if(products.begin(), products.end(), [&productID](const auto pair)
		{
			const Product p = pair.second;
			return p.getProductID() == productID;
		});

		if(it != products.end())
			break;
		else
			cout << "Product Not Found\n";
	}

	int quantityOrdered;

	while(true)
	{
		cout << "Enter Amount Ordered: ";
		cin >> quantityOrdered;

		while(cin.fail())
		{
			cin.clear();
			cin.ignore(100000, '\n');
			cout << "Invalid Amount: ";
			cin >> quantityOrdered;
		}
		cin.ignore(100000, '\n');

		if(quantityOrdered > 0)
			break;
		else
			cout << "Amount Ordered must be greater than 0\n";
	}

	int quantityComplete = 0;

	string priority;
	
	int choice = 0;

	// if 1 2 or 3 then evaluates to true if 0 then evaluates to false which triggers the while to continue
	while(!choice)
	{
		cout << "Select Priority Level\n"
			<< "1. Low\n"
			<< "2. Medium\n"
			<< "3. High\n"
			<< "Choice: ";
			cin >> choice;

			while(cin.fail() || choice < 1 || choice > 3)
			{
				cin.clear();
				cin.ignore(100000, '\n');
				cout << "Invalid Choice: ";
				cin >> choice;
			}
			cin.ignore(100000, '\n');

			switch(choice)
			{
				case 1:
					priority = "Low";
					break;
				case 2:
					priority = "Medium";
					break;
				case 3:
					priority = "High";
					break;
				default:
					choice = 0;
					cout << "Invalid Selection\n";
                                	break;
			}
	}
	string orderStatus = "Pending";
	string stationID = "N/A";

	string dueDate;
	regex pattern("^(0[1-9]|1[0-2])/(0[1-9]|[12][0-9]|3[01])/\\d{4}$");

	while(true)
	{
		cout << "Enter Due Date (MM/DD/YYYY): ";
		cin >> dueDate;

		while(cin.fail() || !regex_match(dueDate, pattern))
		{
			cin.clear();
			cin.ignore(100000, '\n');
			cout << "Invalid Due Date (MM/DD/YYYY): ";
			cin >> dueDate;
		}
        	cin.ignore(100000, '\n');
        	//should be valid date by now
        	break;

	}

	Order o = Order(nextID, productID, quantityOrdered, quantityComplete, priority, orderStatus, stationID, dueDate);
	orders.push_back(o);
}

void editOrder(std::vector<Order>& orders, const std::map<int, Product>& products, const std::map<std::string, Station>& stations)
{
	int orderID;
        cout << "\nEnter Order ID: ";

        cin >> orderID;

        while(cin.fail())
        {
                cin.clear();
                cin.ignore(100000, '\n');
                cout << "Invalid Order ID: ";
                cin >> orderID;
        }
        cin.ignore(100000, '\n');

        auto it = find_if(orders.begin(), orders.end(), [&orderID](const Order& o)
        {
                return o.getOrderID() == orderID;
        });

        if(it == orders.end())
        {
                cout << "Order #" << orderID << " not found.\n";
                return;
        }
        else
        {
                Order& o = *it;
                vector<Order> order;
                order.push_back(o);
                displayOrders(order);

		int choice = 1;
		while(choice != 0)
		{
			try
			{
			cout << "\nEdit Order Details\n"
				<< "1. Quantity Ordered\n"
				<< "2. Quantity Complete\n"
				<< "3. Order Priority\n"
				<< "4. Order Status\n"
				<< "5. Workstation\n"
				<< "6. Due Date\n"
				<< "0. Save/Exit\n"
				<< "Choice: ";
			cin >> choice;

			while(cin.fail() || choice < 0 || choice > 6)
			{
				cin.clear();
				cin.ignore(100000, '\n');
				cout << "Invalid Choice: ";
				cin >> choice;
			}
			cin.ignore(100000, '\n');

			switch(choice)
			{
				case 1:
				{
					//set quantity ordered
					if(o.getOrderStatus() == "Cancelled")
					{
						cout << "Cannot Edit a Cancelled Order\n";
						break;
					}
					else if(o.getOrderStatus() == "Complete")
					{
						cout << "Cannot Edit a Complete Order\n";
						break;
					}

					//station isn't needed to handle to order size

					int qO;
					cout << "Current Order Size: " << o.getQuantityOrdered() << '\n';
					cin  >> qO;

					while(cin.fail() || qO <= 0 || qO < o.getQuantityComplete())
					{
						cin.clear();
						cin.ignore(100000, '\n');
						cout << "Invalid Quantity Ordered: ";
						cin >> qO;
					}
					cin.ignore(100000, '\n');

					o.setQuantityOrdered(qO);
					break;
				}
				case 2:
				{
					//set quantity complete
					if(o.getOrderStatus() == "Cancelled")
                                        {
                                                cout << "Cannot Edit a Cancelled Order\n";
                                                break;
                                        }
                                        else if(o.getOrderStatus() == "Complete")
                                        {
                                                cout << "Cannot Edit a Complete Order\n";
                                                break;
                                        }
                                        else if(o.getStationID() == "N/A")
                                        {
                                                cout << "Order Not Assigned to a Workstation\n";
                                                break;
                                        }

                                        auto itS = stations.find(o.getStationID());

                                        if(itS == stations.end())
                                        {
                                                cout << "Error: Workstation Not Found. Please assign a workstation.\n";
                                                break;
                                        }

                                        const Station& s = itS->second;

                                        if(s.getStatus() == "Under Maintenance")
                                        {
                                                cout << "Error: Workstation under maintenance.\n";
                                                break;
                                        }

                                        int qC;
                                        cout << "Current Units Complete: " << o.getQuantityComplete() << '\n';
                                        cin  >> qC;

                                        while(cin.fail() || qC < 0 || qC > o.getQuantityOrdered())
                                        {
                                                cin.clear();
                                                cin.ignore(100000, '\n');
                                                if(qC > o.getQuantityOrdered())
                                                	cout << "Units Complete cannot be greater than the quantity ordered.\n";
                                                cout << "Invalid Quantity Complete: ";
                                                cin >> qC;
                                        }
                                        cin.ignore(100000, '\n');

                                        o.setQuantityComplete(qC);
					break;
				}
				case 3:
				{
					//set priority
					if(o.getOrderStatus() == "Cancelled")
                                        {
                                                cout << "Cannot Edit a Cancelled Order\n";
                                                break;
                                        }
                                        else if(o.getOrderStatus() == "Complete")
                                        {
                                                cout << "Cannot Edit a Complete Order\n";
                                                break;
                                        }

					string priority;

                                        cout << "Select Priority Level\n"
                                        	<< "1. Low\n"
                                        	<< "2. Medium\n"
                                        	<< "3. High\n"
                                        	<< "Choice: ";
                                        	cin >> choice;

                                	while(cin.fail() || choice < 1 || choice > 3)
                                	{
						cin.clear();
						cin.ignore(100000, '\n');
						cout << "Invalid Choice: ";
						cin >> choice;
                                	}

                                	switch(choice)
                                	{
						case 1:
							priority = "Low";
							break;
						case 2:
							priority = "Medium";
							break;
						case 3:
							priority = "High";
							break;
						default:
							//still shouldn't get triggered
							cout << "Invalid Selection\n";
							return;
					}

                                	o.setPriorityLevel(priority);
					break;
				}
				case 4:
				{
					//set order status
					string status;

					cout << "\nSelect Order Status\n"
						<< "1. Pending\n"
						<< "2. In Progress\n"
						<< "3. On Hold\n"
						<< "4. Complete\n"
						<< "5. Cancelled\n"
						<< "Choice: ";
					cin >> choice;

					while(cin.fail() || choice < 1 || choice > 5)
					{
						cin.clear();
						cin.ignore(100000, '\n');
						cout << "Invalid Choice: ";
						cin >> choice;
					}
					cin.ignore(100000, '\n');

					switch(choice)
					{
						case 1:
						{
							status = "Pending";
							break;
						}
						case 2:
						{
							status = "In Progress";
							break;
						}
						case 3:
						{
							status = "On Hold";
							break;
						}
						case 4:
						{
							status = "Complete";
							break;
						}
						case 5:
						{
							status = "Cancelled";
							break;
						}
						default:
						{
							cout << "Invalid Selection\n";
							return;
						}
					}

					if(status == "Complete" && (o.getQuantityOrdered() != o.getQuantityComplete()))
					{
						cout << "Error: Status cannot be set to complete if Quantity Complete does not match Quantity Ordered.\n";
						break;
					}

					o.setOrderStatus(status);
					break;
				}
				case 5:
				{
					//set workstation

	                                if(o.getOrderStatus() == "Cancelled")
	                                {
                                                cout << "Cannot Edit a Cancelled Order\n";
                                                break;
                                        }
                                        else if(o.getOrderStatus() == "Complete")
                                        {
                                                cout << "Cannot Edit a Complete Order\n";
                                                break;
                                        }

					string stationID;

                                        cout << "Enter Station ID: ";
					cin >> stationID;

                                        while(cin.fail())
                                        {
						cin.clear();
						cin.ignore(100000, '\n');
						cout << "Invalid Station ID: ";
						cin >> stationID;
                                        }
                                        cin.ignore(100000, '\n');

					auto itS = stations.find(stationID);

					if(itS == stations.end())
					{
						cout << "Workstation #" << stationID << " not found.\n";
						break;
					}

                                        const Station& s = itS->second;

                                        if(s.getStatus() == "Under Maintenance")
                                        {
						cout << "Workstation #" << stationID << " is under maintenance.\n";
						break;
                                        }

                                        o.setStationID(stationID);

					break;
				}
				case 6:
				{
					//set due date
					string dueDate;

					cout << "Enter Order Due Date (MM/DD/YYYY): ";
					cin >> dueDate;

					regex pattern("^(0[1-9]|1[0-2])/(0[1-9]|[12][0-9]|3[01])/\\d{4}$");

					while(cin.fail() || !regex_match(dueDate, pattern))
					{
						cin.clear();
						cin.ignore(100000, '\n');
						cout << "Invalid Due Date (MM/DD/YYYY): ";
						cin >> dueDate;
					}
        				cin.ignore(100000, '\n');

        				o.setDueDate(dueDate);

					break;
				}
				case 0:
				{
					saveOrders("orders.txt", orders);
					break;
				}
				default:
				{
					//shouldn't get here
					cout << "Invalid Selection\n";
					break;
				}
			}
			}
			catch (exception ex)
			{
				cout << "Error: " << ex.what() << "\n";
			}
		}
        }
}

void sortedDisplay(const vector<Order>& orders)
{
	int choice = 0;
	cout << "\nSort By:\n"
                << "1. Priority High->Low\n"
                << "2. Priority Low->High\n"
                << "3. Quantity Remaining Asc\n"
                << "4. Quantity Remaining Desc\n"
                << "5. Due Date Asc\n"
                << "6. Due Date Desc\n"
                << "Choice: ";
	cin >> choice;

	while(cin.fail() || choice < 1 || choice > 6)
	{
		cin.clear();
		cin.ignore(100000, '\n');
		cout << "Invalid Choice: ";
		cin >> choice;
	}
	cin.ignore(100000, '\n');

	vector<Order> sorted = orders;

	switch(choice)
	{
		case 1:
			//sort by priority high to low
			sort(sorted.begin(), sorted.end(), [](const Order& a, const Order& b)
			{
				string priorityA = a.getPriorityLevel();
				string priorityB = b.getPriorityLevel();
				int priorityAint;
				int priorityBint;

				if(priorityA == "High")
					priorityAint = 3;
				else if(priorityA == "Medium")
					priorityAint = 2;
				else
					priorityAint = 1;

                                if(priorityB == "High")
                                        priorityBint = 3;
                                else if(priorityB == "Medium")
                                        priorityBint = 2;
                                else
                                        priorityBint = 1;

                                return priorityAint > priorityBint;
			});
			break;
		case 2:
			//sort by priority low to high
                        sort(sorted.begin(), sorted.end(), [](const Order& a, const Order& b)
                        {
                        	//AI advised how to go about this but I wrote it as is
                        	//gives higher priority orders a bigger number and then just compares the numbers
                                string priorityA = a.getPriorityLevel();
                                string priorityB = b.getPriorityLevel();
                                int priorityAint;
                                int priorityBint;

                                if(priorityA == "High")
                                        priorityAint = 3;
                                else if(priorityA == "Medium")
                                        priorityAint = 2;
                                else 
                                        priorityAint = 1;

                                if(priorityB == "High")
                                        priorityBint = 3;
                                else if(priorityB == "Medium")
                                        priorityBint = 2;
                                else 
                                        priorityBint = 1;

                                return priorityAint < priorityBint;
                        });

			break;
		case 3:
			//by quantity remaining ascending
			sort(sorted.begin(), sorted.end(), [](const Order& a, const Order& b)
			{
				return (a.getQuantityOrdered() - a.getQuantityComplete()) < (b.getQuantityOrdered() - b.getQuantityComplete());
			});
			break;
		case 4:
			//by quantity remaining desc
			sort(sorted.begin(), sorted.end(), [](const Order& a, const Order& b)
                        {
                                return (a.getQuantityOrdered() - a.getQuantityComplete()) > (b.getQuantityOrdered() - b.getQuantityComplete());
                        });

			break;
		case 5:
			//by due date asc
			sort(sorted.begin(), sorted.end(), [](const Order& a, const Order& b)
			{
				//AI advised on how to go about this but I wrote it as is
				//turn MM/DD/YYYY into YYYYMMDD to compare
				string dateA = a.getDueDate().substr(6,4) + a.getDueDate().substr(0,2) + a.getDueDate().substr(3,2);
				string dateB = b.getDueDate().substr(6,4) + b.getDueDate().substr(0,2) + b.getDueDate().substr(3,2);

				return dateA < dateB;
			});
			break;
		case 6:
			//by due date desc
                        sort(sorted.begin(), sorted.end(), [](const Order& a, const Order& b)
                        {
                                //turn MM/DD/YYYY into YYYYMMDD to compare
                                string dateA = a.getDueDate().substr(6,4) + a.getDueDate().substr(0,2) + a.getDueDate().substr(3,2); 
                                string dateB = b.getDueDate().substr(6,4) + b.getDueDate().substr(0,2) + b.getDueDate().substr(3,2);

                                return dateA > dateB;
                        });
			break;
		default:
			cout << "Invalid Selection\n";
			return;
	}

	displayOrders(sorted);

}
