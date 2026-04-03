#include <iostream> 
#include <fstream>
#include <string>
#include <limits>
#include "functions.h"

using namespace std;

int main()
{
	int userInput = 0;
	
	while (userInput != 8) 
	{
		displayMenu();
		cin >> userInput;
		cout << endl;
		
		// handle non-integer input
		if (cin.fail()) {
			cin.clear(); 	// clear error state
			// discard invalid input
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
			cout << "\nNot an option. Select again.\n";
			continue;
		}
		
		cout << endl;
		
		// handle integer out of range
		if (userInput < 1 || userInput > 8) {
			cout << "Not an option. Select again.\n";
			continue;
		}
		
		// valid input
		switch (userInput) 
		{
			case 1: readNProcess(); 
					break;
			case 2: readLocations();
					displayLoc(); 
					promptUser();
					break;
			case 3: cloudIndex();
					promptUser(); 
					break;
			case 4: cloudLMH();
					promptUser();
					break;
			case 5: pressureIndex();
					promptUser();
					break;
			case 6: pressureLMH();
					promptUser();
					break;
			case 7: displaySummary();
					promptUser();
					break;
			case 8: exitProgram(); 
					break;
			
		}
	}
	
	return 0;
}

