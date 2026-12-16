#pragma once
#ifndef PAYE_MANUFACTURE_H
#define PAYE_MANUFACTURE_H

#include <vector>
#include <map>
#include <string>

#include "order.h"
#include "product.h"
#include "station.h"

std::vector<Order> loadOrders(const std::string& filename);
void saveOrders(const std::string& filename, const std::vector<Order>& orders);

std::map<int, Product> loadProducts(const std::string& filename);
void saveProducts(const std::string& filename, const std::map<int, Product>& products);

std::map<std::string, Station> loadStations(const std::string& filename);
void saveStations(const std::string& filename, const std::map<std::string, Station>& stations);

void displayOrders(const std::vector<Order>& orders);
void displayProducts(const std::map<int, Product>& products);
void displayStations(const std::map<std::string, Station>& stations);

void displayReport(const std::vector<Order>& orders, const std::map<int, Product>& products);

void filteredView(const std::vector<Order>& orders);
void searchOrder(const std::vector<Order>& orders);

void createNewOrder(std::vector<Order>& orders, const std::map<int, Product>& products, const std::map<std::string, Station>& stations);
void editOrder(std::vector<Order>& orders, const std::map<int, Product>& products, const std::map<std::string, Station>& stations);

void sortedDisplay(const std::vector<Order>& orders);
#endif
