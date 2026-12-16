The Manufacture App is meant to allow easy viewing, management and monitoring of order progress. 
Using this app, managers will be able to view orders, products, and work stations. They will also be able
to create and update orders as well as generate simple reports. Using this app, production staff should be 
be better equipped to track order progress and due dates in one place.

The main functions of the app include the management of work orders (viewing, creating, and updating), 
filtering work orders (status, priority, product, workstation), and the report generation tool.
With an order's ID you can even search for specific orders to avoid scrolling through each one.

The app is written in C++ and uses a variety of std template library containers and 3 custom classes 
to better define, organize and display order information. A vector was used to hold the orders because 
it is of variable size, allows for random access and is easily sorted. A map was used for the products
and the stations because they are sorted by the key (station & product ids) by design. The maps allow 
for simple validation using the map.find() member function. Since ID's are unique by design, they make 
the perfect key to search for and validate for matching order info with station and product info.

This app uses a number of algorithms such as accumulate() for the report generation, find and find if to 
search for orders or validate stations, count_if for the report tool, the sort algorithm for sorting.
For each was also used in the 'displayOrders' function to make sure each one is printed properly. Most of 
these algorithms also came with their own lambda function that were custom written by me and have varying 
levels of complexity. Copy_if was used a a multitude of times in the filter to allow proper filtering for 
a few different filter presets.

To compile this in a Linux environment, you need to have g++ or another compiler installed onto the system.
Using the g++ compiler, you use the g++ command with all the header and implementation files as the paramaters,
the -o flag followed by the executable name. Tab delimited order, station, and product files are required to 
populate the containers and give the app functionality. Some example data is given in the txt files in this 
repo.

This app uses a vector as stated earlier to hold the orders. This is to allow for easy random access and
quick inserts. It also is generally smaller than lists. Maps are used for the product and station entries 
to allow for easy validation for the orders. I made all three classes with the proper setters and getters
to not only ensure all data is valid, but to allow for a potential future extension to this app that allows
further management of products and stations.
