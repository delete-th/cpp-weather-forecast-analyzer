#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>
using std::string;

// ==== declaring structs ====
struct range {
	int start;
	int end;
};

struct configFile {
	range xRange;  
	range yRange;
	string * filenames;  
	int filenameCount;
};

// === city location struct ===
struct cityLocation {
	int x;
	int y;
	int id;
	string name;
};

struct cityData {
	cityLocation* array;
	int count;
};

// === grid struct ===
// struct used for plotting
struct gridStruct {
	int x;
	int y;
	char mark;
};

// === forecast struct ===
// structs used for computing index, LMH, and report 
struct forecastStruct {
	int x;
	int y;
	int nextDay;
};

struct forecastData {
	forecastStruct* array;
	int count;
};

// === ACC and AP Struct ===
// Since ACC and AP have the same formula
// I will use the same function for computing both.
struct ACCNAPStruct {
	string cityName;
	int cityId;
	float average;
	char symbol;
};

struct ACCNAPData {
	ACCNAPStruct* array;
	int count;
};

// == rainProb struct == 
struct rainProb {
	string cityName;
	int probability;
	string ascii;
};

struct rainData {
	rainProb* array;
	int count;
};

// additional feature !!!
// == temperature struct == 
struct tempData {
	float* celsius;
	float* fahrenheit;
	int count;
};

#endif
