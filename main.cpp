#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

#include "order.h"
#include "product.h"
#include "station.h"
#include "manufacture.h"

using namespace std;

int main()
{

	const string ordersFile = "orders.txt";
	const string productsFile = "products.txt";
	const string stationsFile = "stations.txt";

	vector<Order> orders;
	map<int, Product> products;
	map<string, Station> stations;

	try
	{
		orders = loadOrders(ordersFile);
		products = loadProducts(productsFile);
		stations = loadStations(stationsFile);
	}
	catch(exception ex)
	{
		cout << "Error: " << ex.what() << '\n';
		return 0;
	}

	int choice = 1;

	while(choice != 0)
	{
		//learned my lesson lining the arrows up in manufacturing.cpp
		cout << "\n----------Manufacturing App Menu----------\n"
			<< "1. Display All Orders\n"
			<< "2. Sorted Order Display\n"
			<< "2. Display Products\n"
			<< "3. Display Stations\n"
			<< "4. Filter Orders\n"
			<< "5. Search Orders\n"
			<< "6. Start New Order\n"
			<< "7. Edit Order\n"
			<< "8. Generate Report\n"
			<< "0. Save & Exit\n"
			<< "Choice: ";

		cin >> choice;
		while(cin.fail() || choice < 0 || choice > 8)
		{
			cin.clear();
			cin.ignore(100000, '\n');
			cout << "Invalid Menu Option: ";
			cin >> choice;
		}
		cin.ignore(100000, '\n');

		switch(choice)
		{
			case 1:
				displayOrders(orders);
				break;
			case 2:
				sortedDisplay(orders);
				break;
			case 3:
				displayProducts(products);
				break;
			case 4:
				displayStations(stations);
				break;
			case 5:
				filteredView(orders);
				break;
			case 6:
				searchOrder(orders);
				break;
			case 7:
				createNewOrder(orders, products, stations);
				break;
			case 8:
				editOrder(orders, products, stations);
				break;
			case 9:
				displayReport(orders, products);
				break;
			case 0:
				try
				{
					saveOrders(ordersFile, orders);
					saveProducts(productsFile, products);
					saveStations(stationsFile, stations);
					cout << "Data saved. Exiting.\n";
				}
				catch (exception ex)
				{
					cout << "Error: " << ex.what() << '\n';
				}
				break;
		}
		if(choice != 0)
		{
			//so the menu doesn't push the output up so far
			cout << "\nEnter to continue...";
			cin.ignore();
		}
	}

	return 0;
}

