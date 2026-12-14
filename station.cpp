#include <string>
#include <stdexcept>
#include "station.h"
#include <regex>

using namespace std;

Station::Station(const string& stationID, const string& stationName, const string& department, const string& status)
{
	setStationID(stationID);
	setStationName(stationName);
	setDepartment(department);
	setStatus(status);
}

void Station::setStationID(const string& stationID)
{
	regex pattern("^WS-\\d{3}$");

	if(regex_match(stationID, pattern))
	{
		if(stationID == "WS-000")
			throw invalid_argument("Station ID cannot be WS-000.\n");
		else
			StationID = stationID;
	}
	else
		throw invalid_argument("Station ID must be in the following format: 'WS-###'.\n");
}

void Station::setStationName(const string& stationName)
{
	if(stationName.size() >= 6) //can't think of a piece of machinery that has less than 6 letters
		StationName = stationName;
	else
		throw invalid_argument("Station Name must be greater than or equal to 6 characters.\n");
}

void Station::setDepartment(const string& department)
{
	if(department.size() >= 2)//allows acronyms
		Department = department;
	else
		throw invalid_argument("Department name must be greater than 1 character.\n");
}

void Station::setStatus(const string& status)
{
	if(status == "Operational" || status == "Under Maintenance")
		Status = status;
	else
		throw invalid_argument("Station Status must be 'Operational' or 'Under Maintenance'");
}
