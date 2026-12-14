#pragma once
#ifndef PAYE_STATION_H
#define PAYE_STATION_H

#include <string>

class Station
{
	private:
		std::string StationID;
		std::string StationName;
		std::string Department;
		std::string Status;

	public:
		Station(const std::string& stationID, const std::string& stationName, const std::string& department, const std::string& status);

		std::string getStationID() const {return StationID;}
		void setStationID(const std::string&);

		std::string getStationName() const {return StationName;}
		void setStationName(const std::string&);

		std::string getDepartment() const {return Department;}
		void setDepartment(const std::string&);

		std::string getStatus() const {return Status;}
		void setStatus(const std::string&);
};

#endif
