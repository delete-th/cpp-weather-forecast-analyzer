#include <iostream>
#include <string>
#include <fstream> 
#include <vector> // used for temporary storages
#include <algorithm>
#include <iomanip> // used for setting decimal places
#include "functions.h"
#include "structs.h"

using namespace std;

// Full Name: Thea Gardiola Saguid
// UOW Number : 8691836
// Assignment 1


// some function protoypes:
void exitProgram();
void dispGrid(int xStart, int xEnd, int yStart, int yEnd, 
			  const gridStruct * plotData, int dataSize);
forecastData readFile(string filename);
template <typename T>
void deallocate(T*& array);
ACCNAPData computeACCNAP(cityData cities, forecastData forecast);
string drawRainAscii(int probability);
tempData computeTemperature(ACCNAPData accData, 
							ACCNAPData apData, rainData rain);

// displays Menu
// simple print statements
void displayMenu()
{
	cout << "Student ID: 8691836" << endl;
	cout << "Student Name: Thea Gardiola Saguid" << endl;
	cout << "------------------------------------" << endl;
	cout << "Welcome to Weather Information Processing System!" << endl;
	cout << endl;
	cout << "1)   Read in and process a configuration file" << endl;
	cout << "2)   Display city map" << endl;
	cout << "3)   Display cloud coverage map (cloudiness index)" << endl;
	cout << "4)   Display cloud coverage map (LMH symbols)" << endl;
	cout << "5)   Display atmospheric pressure map (pressure index)" << endl;
	cout << "6)   Display atmospheric pressure map (LMH symbols)" << endl;
	cout << "7)   Show weather forecast summary report" << endl;
	cout << "8)   Quit" << endl;
	cout << endl;
	cout << "Please enter your choice: ";

}


// === split string (given code in lecture) !! ===

vector<string> splitString(string str, string delim) 
{
	vector<string> result;
	size_t pos = 0;
	string token;
	
	while ((pos = str.find(delim)) != string::npos) 
	{
		token = str.substr(0, pos);
		result.push_back(token);
		str.erase(0, pos + delim.length());
	}
	
	if (!str.empty())
		result.push_back(str);
	
	return result;
}

// ==== declaring global pointer ====
configFile * config = nullptr;


void readNProcess()
{
	// overwrite old config file if it exists.
	string overwrite;
	if (config != nullptr) {
		cout << "This will overwrite the previous config file loaded. Continue? (y/n): ";
		cin >> overwrite;
		
		if (overwrite == "y") {
			delete [] config->filenames;
			delete config;
			config = nullptr;
		} else {
			exitProgram();
		  }
	}
	
	string filename;
	cout << "[ Read in and process a configuration file ]" << endl;
	cout << "Please enter config filename: ";
	cin >> filename;
	
	cout << endl;
	
	ifstream file(filename);
	if (!file) {
		cout << endl;
		cout << "Can't open file." << endl;
		return;
	}
	
	configFile* newConfig = new configFile;
	newConfig->xRange = {0, 0};		// array to store xy values of Xaxis.
	newConfig->yRange = {0, 0};		// array to store xy values of Yaxis.
	vector<string> tempFilenames;
	
	string line;
	while (getline(file, line)) {
		if (line.empty() || line.substr(0,2) == "//") continue; // ignore comments
		
		if (line.find("=") != string::npos) {
			vector<string> key_value = splitString(line, "=");
			if (key_value.size() == 2) {
				string key = key_value[0];   // stores "GridX_IdxRange"
				string value = key_value[1]; // stores "0-8"
				
				vector<string> bounds = splitString(value, "-");
				if (bounds.size() == 2) {	 
					int start = stoi(bounds[0]);	// stores 0 as an int
					int end = stoi(bounds[1]);		// stores 8 as an int
					
					if (key == "GridX_IdxRange")
						newConfig->xRange = {start, end}; // stores in array
					else if (key == "GridY_IdxRange")
						newConfig->yRange = {start, end}; // stores in array
					
					cout << "Reading in " << key << " : " << 
					start << "-" << end << " ... done!" << endl; 
				}
				
			}
		} else {
				if (tempFilenames.empty()) {
					cout << endl;
					cout << "Storing data from input file : " << endl;
				}
		  		tempFilenames.push_back(line);
		  		cout << line << " ... done! " << endl;
		  }
		  
	}
	
	cout << endl;
	cout << "All records successfully stored. Going back to main menu ... "
	<< endl;
	cout << endl;
	file.close();
	
	// dynamically allocate filenames
	newConfig->filenameCount = tempFilenames.size();
	newConfig->filenames = new string[newConfig->filenameCount];
	
	for (int i = 0; i < newConfig->filenameCount; ++i)
		newConfig->filenames[i] = tempFilenames[i];
	
	// assign to global config for other functions to access.
	config = newConfig;
	
}


void dispGrid(int xStart, int xEnd, int yStart, int yEnd, 
			  const gridStruct * plotData, int dataSize) {
	// calculate grid size
    int xCol = xEnd - xStart + 1;
    int yRow = yEnd - yStart + 1;

    // top border
    string padding = "   ";
    cout << padding;
    for (int j = 0; j <= xCol + 1; j++) {
        cout << "#" << "  ";
    }
    cout << "\n";

   	// y labels
    for (int i = 0; i < yRow; i++) 
    {
        int yLabel = yEnd - i;
        if (yLabel < 10)
            cout << " " << yLabel << " ";
        else
            cout << yLabel << " ";
            
        // populate grid content
        for (int j = 0; j <= xCol + 1; j++) {
            if (j == 0 || j == xCol + 1) {
                cout << "#" << "  ";
            } else {
                bool found = false;
                for (int k = 0; k < dataSize; k++) {
                	// use alias to reference plotData coordinates
                    const gridStruct& entry = plotData[k];
                    if (entry.x == xStart + j - 1 && entry.y == yLabel) {
                        cout << entry.mark << "  ";
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "  " << " ";
            }
        }
        // end row yRow
        cout << "\n";
    }

    // bottom border
    cout << padding;
    for (int j = 0; j <= xCol + 1; j++) {
        cout << "#" << "  ";
    }
    cout << "\n";

    // x-axis labels
    cout << "      ";
    for (int j = 0; j < xCol; j++) {
        int xLabel = xStart + j;
        if (xLabel < 10)
            cout << xLabel << "  ";
        else
            cout << xLabel << " ";
    }
    cout << "\n";
}

// ==== global variable for cityData struct ===
cityData cities;
// declaring global pointer for gridArray.
gridStruct * locGrid = nullptr;
int locCount;

void readLocations() 
{
	// read in and process city locations

	// initialize pointer for cities.array
	cities.array = nullptr;
	
	// if config pointer is pointing to none, prompt load in.
	if (config == nullptr || config->filenameCount == 0) {
		cout << "No config file loaded. Select Option (1) to load in." 
		<< endl;
		return;
	}
	
	// from filenames, get citylocation.txt and store in filename.
	string filename = config->filenames[0];
	ifstream file(filename);
	
	// unable to open file error.
	if (!file) {
		cout << "Can't open city locations file: " <<
		filename << endl;
		return;
	}
	
	
	// declare empty vector as temporary storage with flexible size.
	vector<cityLocation> tempStorage;
	vector<gridStruct> gridStorage;
	
	
	string line;
	while (getline(file, line)) {
		if (line.empty() || line.substr(0, 2) == "//") continue;
		
		// split line into 3 parts. (delimeter "-")
		vector<string> parts = splitString(line, "-");
		// ignore if there are no 3 parts.
		if (parts.size() != 3) continue;
		
		// remove brackets from the coordinates. [x, y]
		string coord = parts[0];
		coord.erase(remove(coord.begin(), coord.end(), '['), coord.end());
		coord.erase(remove(coord.begin(), coord.end(), ']'), coord.end());
		
		// split string again and get x and y. (delimeter ",")
		vector<string> coords = splitString(coord, ",");
		if (coords.size() != 2) continue;
		
		// store split string values into their variables.
		cityLocation city; // initialize struct
		city.x = stoi(coords[0]); // stoi() converts to int.
		city.y = stoi(coords[1]);
		city.id = stoi(parts[1]);
		city.name = parts[2];
		// temporarily store
		tempStorage.push_back(city);

			 
		// put x, y and id into struct and store in gridStorage.
		gridStruct grid;
		grid.x = stoi(coords[0]);
		grid.y = stoi(coords[1]);
		grid.mark = parts[1][0];
		// temporarily store
		gridStorage.push_back(grid);

	}
	
	file.close();
	
	// transfer to dynamic array
	locCount = tempStorage.size();
	// to be used by other functions.
	cities.array = new cityLocation[locCount];
	cities.count = locCount;
	// to be used by displayLoc()
	locGrid = new gridStruct[locCount];
	
	for (int i = 0; i < locCount; i++) {
		cities.array[i] = tempStorage[i];
		locGrid[i] = gridStorage[i];
	}
		

}

// function used for option (2).
void displayLoc() 
{
	cout << "You selected 2.\n";
	cout << endl;
	
	if (config == nullptr || config->filenameCount == 0) {
		return;
	}
	
	// display city locations in the grid using function.
	// uses global pointer locGrid.
	// uses global variable locCount. 
	dispGrid(config->xRange.start, config->xRange.end, 
			 config->yRange.start, config->yRange.end, 
			  locGrid, locCount);
			  
	// deallocate memory for locGrid.
	deallocate(locGrid);
}



// === global cloud array pointer ===
// declaring pointer for cloudCover.
forecastStruct* cloudArray = nullptr;

void cloudIndex() 
{
	cout << "You selected 3.\n";
	cout << endl;
	
	// if config pointer is pointing to none, prompt load in.
	if (config == nullptr || config->filenameCount == 0) {
		cout << "No config file loaded. Select Option (1) to load in." 
		<< endl;
		return;
	}
	
	string cloudFilename = config->filenames[1];
	forecastData result = readFile(cloudFilename);
	
	if (result.array == nullptr || result.count == 0) {
		cout << "No data read from file.\n";
		return; 
	}
	
	if (cloudArray != nullptr) {
		delete [] cloudArray;
		cloudArray = nullptr;
	}
	
	cloudArray = result.array;
	int count = result.count;

	gridStruct* cloudGridIndex = new gridStruct[count];
	
	for (int i = 0; i < count; ++i) {
		int day = cloudArray[i].nextDay;
		
		if (day >= 0 && day < 100) {
			int index = day / 10;
			
			cloudGridIndex[i].x = cloudArray[i].x;
			cloudGridIndex[i].y = cloudArray[i].y;
			cloudGridIndex[i].mark = '0' + index; // convert index to char.
		} else {
		  	cloudGridIndex[i].x = cloudArray[i].x;
		  	cloudGridIndex[i].y = cloudArray[i].y;
		  	cloudGridIndex[i].mark = 'X';	
		  }
	}	
	
	dispGrid(config->xRange.start, config->xRange.end, 
			 config->yRange.start, config->yRange.end, 
			 cloudGridIndex, count);
	
	
	deallocate(cloudGridIndex);
}


void cloudLMH() 
{
	cout << "You selected 4.\n";
	cout << endl;

	// if config pointer is pointing to none, prompt load in.
	if (config == nullptr || config->filenameCount == 0) {
		cout << "No config file loaded. Select Option (1) to load in." 
		<< endl;
		return;
	}
	
	string cloudFilename = config->filenames[1];
	forecastData result = readFile(cloudFilename);
	
	if (result.array == nullptr || result.count == 0) {
		cout << "No data read from file.\n";
		return; 
	}

	if (cloudArray != nullptr) {
		delete [] cloudArray;
		cloudArray = nullptr;
	}
	
	cloudArray = result.array;
	int count = result.count;
	
	gridStruct* cloudGridLMH = new gridStruct[count];
	
	for (int i = 0; i < count; ++i) {
		int day = cloudArray[i].nextDay;
		cloudGridLMH[i].x = cloudArray[i].x;
		cloudGridLMH[i].y = cloudArray[i].y;
					
		if (day >= 0 && day < 35) {
			cloudGridLMH[i].mark = 'L';
		} else if (day >= 35 && day < 65) {
			cloudGridLMH[i].mark = 'M';
		} else if (day >= 65 && day < 100) {
			cloudGridLMH[i].mark = 'H';
		} else {
		  	cloudGridLMH[i].mark = 'X';	
		  }
	}	
	
	dispGrid(config->xRange.start, config->xRange.end, 
			 config->yRange.start, config->yRange.end, 
			 cloudGridLMH, count);
	
	
	deallocate(cloudGridLMH);
}


// === declaring pointer for pressureArray ===
forecastStruct* pressureArray = nullptr;

void pressureIndex() 
{
	cout << "You selected 5.\n";
	cout << endl;

	// if config pointer is pointing to none, prompt load in.
	if (config == nullptr || config->filenameCount == 0) {
		cout << "No config file loaded. Select Option (1) to load in." 
		<< endl;
		return;
	}
	
	string pressFilename = config->filenames[2];
	forecastData result = readFile(pressFilename);
	
	if (result.array == nullptr || result.count == 0) {
		cout << "No data read from file.\n";
		return; 
	}
	
	forecastStruct* pressureArray = result.array;
	int count = result.count;

	gridStruct* pressureGrid = new gridStruct[count];
	
	for (int i = 0; i < count; ++i) {
		int day = pressureArray[i].nextDay;
		
		if (day >= 0 && day < 100) {
			int index = day / 10;
			
			pressureGrid[i].x = pressureArray[i].x;
			pressureGrid[i].y = pressureArray[i].y;
			pressureGrid[i].mark = '0' + index; // convert index to char.
		} else {
		  	pressureGrid[i].x = pressureArray[i].x;
		  	pressureGrid[i].y = pressureArray[i].y;
		  	pressureGrid[i].mark = 'X';	
		  }
	}	
	
	dispGrid(config->xRange.start, config->xRange.end, 
			 config->yRange.start, config->yRange.end, 
			 pressureGrid, count);
	
	
	deallocate(pressureGrid);
	
}


void pressureLMH() 
{
	cout << "You selected 6.\n";
	cout << endl;

	// if config pointer is pointing to none, prompt load in.
	if (config == nullptr || config->filenameCount == 0) {
		cout << "No config file loaded. Select Option (1) to load in." 
		<< endl;
		return;
	}
	
	string pressureFilename = config->filenames[2];
	forecastData result = readFile(pressureFilename);	// read pressure.txt
	
	if (result.array == nullptr || result.count == 0) {
		cout << "No data read from file.\n";
		return; 
	}

	if (pressureArray != nullptr) {
		delete [] pressureArray;
		pressureArray = nullptr;
	}
	
	pressureArray = result.array;
	int count = result.count;
	
	gridStruct* pressGridLMH = new gridStruct[count];
	
	for (int i = 0; i < count; ++i) {
		int day = pressureArray[i].nextDay;
		pressGridLMH[i].x = pressureArray[i].x;
		pressGridLMH[i].y = pressureArray[i].y;
		
		// determine LMH symbol
		if (day >= 0 && day < 35) {
			pressGridLMH[i].mark = 'L';
		} else if (day >= 35 && day < 65) {
			pressGridLMH[i].mark = 'M';
		} else if (day >= 65 && day < 100) {
			pressGridLMH[i].mark = 'H';
		} else {
		  	pressGridLMH[i].mark = 'X';	// for values out of range
		  }
	}	
	
	dispGrid(config->xRange.start, config->xRange.end, 
			 config->yRange.start, config->yRange.end, 
			 pressGridLMH, count);
	
	deallocate(pressGridLMH);
}


forecastData readFile(string filename) {
	forecastData result;
	result.array = nullptr;
	result.count = 0;
	
	ifstream file(filename);
	if (!file) {
		cout << "Can't open file : " << filename << endl;
		cout << endl;
		return result;
	}
	
	// declare temporary storage
	vector<forecastStruct> tempStorage;
	
	string line;
	while (getline(file, line)) {
		if (line.empty() || line.substr(0, 2) == "//")
		continue;
		
		// split line to 2 parts (delimeter: "-")
		vector<string> parts = splitString(line, "-");
		// ignore if there parts are less than 2.
		if (parts.size() != 2) continue;
		
		// remove brackets from coordinates. [x,y]
		string coord = parts[0];
		coord.erase(remove(coord.begin(), coord.end(), '['), coord.end());
		coord.erase(remove(coord.begin(), coord.end(), ']'), coord.end());
		
		// split coords string. (delimeter: ",")
		vector<string> coords = splitString(coord, ",");
		if (coords.size() != 2) continue;
		
		// store split string values into their variables.
		forecastStruct forecast; 
		forecast.x = stoi(coords[0]);
		forecast.y = stoi(coords[1]);
		forecast.nextDay = stoi(parts[1]);
		
		// store into tempStorage first.
		tempStorage.push_back(forecast);

	}
	file.close();
	
	// transfer tempStorage to struct.
	result.count = tempStorage.size();
	if (result.count > 0) {
		result.array = new forecastStruct[result.count];
		for (int i = 0; i < result.count; i++) {
			result.array[i] = tempStorage[i];
		}	
	}
	
	return result;
}

// === helper functions for computeACCNAP() ===
// checks if a given name does not exist in the nameList
bool isUniqueName(string* nameList, int size, const string& name) 
{
	for (int i = 0; i < size; ++i) {
		if (nameList[i] == name) return false;
	}
	return true;
}

// checks if two coordinate pairs (x1, y1) and (x2, y2) are the same
bool isSameCoord(int x1, int y1, int x2, int y2) {
	return x1 == x2 && y1 == y2;
}

// checks if the coordinate (x, y) is not found in the list of visited coords.
bool isUniqueCoord(int* xList, int* yList, int size, int x, int y) {
	for (int i = 0; i < size; ++i) {
		if (xList[i] == x && yList[i] == y) return false;
	}
	return true;
}

// checks if the coordinate (x, y) matches any city in cityCoords.
bool isCityCoord(cityLocation* cityCoords, int coordCount, int x, int y) {
    for (int i = 0; i < coordCount; ++i) {
        if (cityCoords[i].x == x && cityCoords[i].y == y)
            return true;
    }
    return false;
}

/*
since ACC and AP have the same formula, i only use one function 
for both cloud and pressure data.
*/
ACCNAPData computeACCNAP(cityData cities, forecastData forecast) 
{
	// make array of strings that has size of cities.count
	string* uniqueNames = new string[cities.count];
	// initialize uniqueCount used for counting how many 
	// unique cities there are
	int uniqueCount = 0;
		
	for (int i = 0; i < cities.count; i++) {
		if (isUniqueName(uniqueNames, uniqueCount, cities.array[i].name)) {
			uniqueNames[uniqueCount++] = cities.array[i].name;
		}
	}
	
	// prepare result array
	ACCNAPData result;
	result.count = uniqueCount;
	result.array = new ACCNAPStruct[uniqueCount];
	
	// get cities unique by name.
	for (int index = 0; index < uniqueCount; ++index) {
		string cityName = uniqueNames[index];
		int cityId = -1; 
		
		// collect city coords and id for this city name
		cityLocation* cityCoords = new cityLocation[cities.count];
		int coordCount = 0;
		
		
		for (int i = 0; i < cities.count; ++i) {
			if (cities.array[i].name == cityName) {
				cityCoords[coordCount++] = cities.array[i];
				if (cityId == -1) {
					cityId = cities.array[i].id;
				}
			}
		}
		
		// declare variables for computation (both AP and ACC)
		// ave = ((values of city) + (values of city perimeter))  / num of cells
		int cityAreaSum = 0; 	// (values of city)
		int perimeterSum = 0; 	// (values of city perimeter))
		int gridArea = 0;		// total number of cells occupied
		
		// arrays to track already visited perimeter coords
		int* visitedX = new int[forecast.count * 8];
		int* visitedY = new int[forecast.count * 8];
		int visitedCount = 0;
		
		// surrounding cells formula
		int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
		int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};
		
		// loop through each coordinate
		for (int i = 0; i < coordCount; ++i) {
			int x = cityCoords[i].x;
			int y = cityCoords[i].y;
			
			// match forecast data 
			for (int j = 0; j < forecast.count; ++j) {
				if (forecast.array[j].x == x && forecast.array[j].y == y) {
					// if forecast coordinate is a city coordinate
					// add to cityAreaSum, increment gridArea
					cityAreaSum += forecast.array[j].nextDay;
					++gridArea;
					break;
				}
			}
			
			// loop through surrounding cells of this coordinate
			for (int d = 0; d < 8; ++d) {
				int nx = x + dx[d];
				int ny = y + dy[d];
				
				// if out of bounds, skip this coordinate.
				if (nx < config->xRange.start || nx > config->xRange.end ||
				    ny < config->yRange.start || ny > config->yRange.end) {
				    continue; }
				  
				// skip if perimeter coord is already a city coord
    			if (isCityCoord(cityCoords, coordCount, nx, ny)) continue;
    			
				 // skip if already visited in previous loop
				 if (!isUniqueCoord(visitedX, visitedY, visitedCount, nx, ny)) 
				 	continue;
				
				// after processing, put coordinate in visited coords.
				 visitedX[visitedCount] = nx;
				 visitedY[visitedCount] = ny;
				 ++visitedCount;
				 
				 // match forecast data
				 for (int j = 0; j < forecast.count; ++j) {
				 	if (forecast.array[j].x == nx && forecast.array[j].y == ny) {
				 		// add current coord to perimeterSum, increment gridArea
				 		perimeterSum += forecast.array[j].nextDay;
				 		++gridArea;
				 		break;
				 	}
				 }
				 
			}
		}
		
		// compute ACC or AP
		float ave = 0;
		if (gridArea > 0)
			ave = static_cast<float>(cityAreaSum + perimeterSum) / gridArea;
		
		// determine symbol
		char symbol;
		if (ave >= 0 && ave < 35) {
			symbol = 'L';
		} else if (ave >= 35 && ave < 65) {
			symbol = 'M';
		} else if (ave >= 65 && ave < 100) {
			symbol = 'H';
		} else {
			symbol = 'X';  // for values out of range
		}
		
		// store result
		result.array[index].cityName = cityName;
		result.array[index].cityId = cityId;
		result.array[index].average = ave;
		result.array[index].symbol = symbol;
		
		// clean up temp arrays
		delete [] cityCoords;
		delete [] visitedX;
		delete [] visitedY;
	}
	
	delete [] uniqueNames;
	return result;

}


rainData computeRainProb(ACCNAPData accData, ACCNAPData apData) {
    // prepare result struct
    rainData result;
    result.count = accData.count;
    result.array = new rainProb[result.count];
	
	// iterate through AP and ACC symbols
    for (int i = 0; i < result.count; ++i) {
        char apSymbol = apData.array[i].symbol;
        char accSymbol = accData.array[i].symbol;
        int prob = 0;
		
		// determine symbol
        if (apSymbol == 'L' && accSymbol == 'H') prob = 90;
        else if (apSymbol == 'L' && accSymbol == 'M') prob = 80;
        else if (apSymbol == 'L' && accSymbol == 'L') prob = 70;
        else if (apSymbol == 'M' && accSymbol == 'H') prob = 60;
        else if (apSymbol == 'M' && accSymbol == 'M') prob = 50;
        else if (apSymbol == 'M' && accSymbol == 'L') prob = 40;
        else if (apSymbol == 'H' && accSymbol == 'H') prob = 30;
        else if (apSymbol == 'H' && accSymbol == 'M') prob = 20;
        else if (apSymbol == 'H' && accSymbol == 'L') prob = 10;

		// store data
        result.array[i].cityName = accData.array[i].cityName;  
        result.array[i].probability = prob;
        result.array[i].ascii = drawRainAscii(prob);       
    }

    return result;
}

// returns string of the ascii graphics based on probability.
string drawRainAscii(int probability) {
    switch (probability) {
        case 90:
            return "~~~~\n~~~~~\n\\\\\\\\\\";
        case 80:
            return "~~~~\n~~~~~\n \\\\\\\\";
        case 70:
            return "~~~~\n~~~~~\n  \\\\\\";
        case 60:
            return "~~~~\n~~~~~\n   \\\\";
        case 50:
            return "~~~~\n~~~~~\n    \\";
        case 40:
            return "~~~~\n~~~~~\n";
        case 30:
            return "~~~\n~~~~";
        case 20:
            return "~~\n~~~";
        case 10:
            return "~\n~~";
        default:
            return "";
    }
}

// additional feature !!
tempData computeTemperature(ACCNAPData accData, ACCNAPData apData, rainData rain) {
    tempData result;
    result.count = accData.count;
    result.celsius = new float[result.count];
    result.fahrenheit = new float[result.count];

	// takes ACC, AP and rainProb data to compute average temperature.
    for (int i = 0; i < result.count; ++i) {
        float cloud = accData.array[i].average;
        float pressure = apData.array[i].average;
        int rainProb = rain.array[i].probability;
		
		// not accurate formula. (placeholder)
        float tempC = (100 - cloud) + (pressure / 2.0) - (rainProb / 4.0);
        float tempF = (tempC * 9.0 / 5.0) + 32;

		// offers both units of temperature.
        result.celsius[i] = tempC;
        result.fahrenheit[i] = tempF;
    }

    return result;
}



void displaySummary() {
	cout << "You selected 7.\n";
	cout << endl;
	
	// if config pointer is pointing to none, prompt load in.
	if (config == nullptr || config->filenameCount == 0) {
		cout << "No config file loaded. Select Option (1) to load in." 
		<< endl;
		return;
	}
	
	// read location.txt if not yet loaded in
	if (cities.array == nullptr) {
		readLocations();
	}
	
	// get files
	string cloudFilename = config->filenames[1];
	string pressureFilename = config->filenames[2];
	
	// read files
	forecastData cloudData = readFile(cloudFilename);
	forecastData pressureData = readFile(pressureFilename);
	
	// compute AP and ACC
	ACCNAPData accData = computeACCNAP(cities, cloudData);
	ACCNAPData apData =  computeACCNAP(cities, pressureData);
	
	// compute rain probability and get ascii graphics
	rainData curRainData = computeRainProb(accData, apData);
	
	// Additional feature !!! : Average temperature
	   tempData tempResults = computeTemperature(accData, apData, curRainData);
	
	// display summary
	cout << "\nWeather Forecast Summary Report\n";
	cout << "-------------------------------\n";
	
	for (int i = 0; i < accData.count; ++i) {
		// city names and IDs are in the same order
		cout << endl;
		cout << "City Name: " << accData.array[i].cityName << "\n";
		cout << "City ID  : " << accData.array[i].cityId << "\n";
		
		cout << "Ave. Cloud Cover    (ACC)       : " 
		     << fixed << setprecision(2) << accData.array[i].average 
		     << "  (" << accData.array[i].symbol << ")\n";

		cout << "Ave. Pressure       (AP)        : " 
		     << fixed << setprecision(2) << apData.array[i].average 
		     << "  (" << apData.array[i].symbol << ")\n";
		
		cout << "Probability of Rain (%)         : " 
			 << curRainData.array[i].probability << "%\n";
		cout << curRainData.array[i].ascii << "\n";
		
		cout << endl;
		cout << "Additional Feature !!" << endl;
		cout << "Estimated Avg Temperature       : " 
     		 << fixed << setprecision(2) << tempResults.celsius[i] 
     		 << "°C / " << tempResults.fahrenheit[i] << "°F\n";

		
	}
	cout << "\n";
	
	// after using function to display, deallocate.
	deallocate(apData.array);
	deallocate(accData.array);
	deallocate(curRainData.array);
	deallocate(locGrid);
	deallocate(tempResults.celsius);
	deallocate(tempResults.fahrenheit);
									   	
}

// takes in any pointer to an 
// array with any type of content
// saves 3 lines of code for every function (elegant)
template <typename T>
void deallocate(T*& array) {
    if (array != nullptr) {
        delete[] array;
        array = nullptr; 
    }
}

void exitProgram() 
{
	// deallocate global pointers
	if (config != nullptr) {
	deallocate(config->filenames);
	delete config;	// because it's a single object pointer
	}
	
	deallocate(cloudArray);
	deallocate(pressureArray);
	deallocate(cities.array);

	
	cout << "Memory deallocated." << endl;
	cout << "Exiting program ... \n";
	exit(0);
}

// prompt user to press <enter> 
void promptUser()
{
	cout << endl;
	cout << "Press <enter> to go back to main menu ... ";
	cin.ignore();
	char temp = 'x';
	while (temp != '\n')
    	cin.get(temp);
	cout << endl;	
}


