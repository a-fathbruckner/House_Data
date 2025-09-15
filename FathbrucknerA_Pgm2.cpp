//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// Program: Read data about houses and their market status
// Process: Reads data from a file, sorts it, and pull up a menu of options that will run unill the end option is chosen, you can search for a house, sell a house, view for sale houses, view sold houses by type of house.
// Results: Only house id 1150, and 1119 are sold at the start.  
//
// Class: CS2020
// Section: 1002
// Term: Spring 2025
// Author: Austin Fathbruckner
//
// Reflection: I had issues with the enumeration because I spelled it wrong in the function parimiter and it took me awhile to find where that issue was at. I also had to think about how to do the bool for sold and for sale. I overall had not many issues with this program. 
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

const string DATA = "Pgm2.txt"; //sets the name of the input file

enum HouseStyles { TUDOR = 1, FARMHOUSE = 2, CRAFTMAN = 3, COLONIAL = 4, MODERN = 5 }; //makes a enumeration for the house style

struct House //creates a struct for all the data of one house
{
	int ID;
	HouseStyles style;
	int bedrooms;
	double baths;
	double garages;
	int year;
	int sqrfootage;
	double price;
	double taxes;
	bool isSold;
};

int readData(vector<House>&); //perimiters so main can be on top
void sortHouse(vector<House>&);
int menu(int);
int findaHouse(vector<House>, int);
void forsaleHouses(vector<House>);
int sellaHouse(vector<House>&, int);
int soldHousesByStyle(vector<House>, int);
string outputStyle(enum HouseStyles);

int main() {
	int option = 0; //delares variables being used in main
	int numOfHouses = 0;
	int ID;
	int input;
	int style;

	vector<House> houseData; //makes the stuct a vector

	readData(houseData); //calls functions to read and sort data
	
	while (option != 5) { //runs menu untill 5 is inputed
		option = menu(0);

		if (option == 1) {
			cout << "Enter house id: "; //inputs and call find function
			cin >> ID;
			input = findaHouse(houseData, ID);

			if (input == -1) { //calls back if ID exist or not
				cout << "Error: House with ID=" << ID << " is not found." << endl;
				cout << endl;
			}
			else {
				cout << "House with ID=" << ID << " found." << endl;
				cout << endl;
			}
		}

		if (option == 3) { //calls for sale houses
			forsaleHouses(houseData);
		}

		if (option == 2) { //inputs and call function to sell a house
			cout << "Enter house id: ";
			cin >> ID;
			input = sellaHouse(houseData, ID);
			if (input == -1) { //fails if ID is not found
				cout << "Error: House with ID=" << ID << " is not found." << endl;
				cout << endl;
			}
		}

		if (option == 4) { //inputs and finds a sold house by style
			cout << "Please enter house style [TUDOR=1, FARMHOUSE=2, CRAFTSMAN=3, COLONIAL=4, MODERN=5]: ";
			cin >> style;
			input = soldHousesByStyle(houseData, style);

			if (input == -1) { //fails if cant find
				cout << "Error: House with style=" << style << " is not found." << endl;
				cout << endl;
			}
		}
	}

	return 0;
}

int readData(vector<House>& houseData) {
	ifstream houseInfo; //delcares info file, temp house data, and sold status
	string soldStatus;
	House tempHouse;
	int styleInt = 0;
	int numOfHouses = 0;
	int result;

	houseInfo.open(DATA); //opens file

	if (!(houseInfo.is_open())) { //fails if file cant open
		cout << "Error unable to open file!" << endl;
		result = -1;
		return result;
	}

	while (!(houseInfo.eof())) { //reads file itll its empty 
		houseInfo >> tempHouse.ID;
		houseInfo >> styleInt;
		houseInfo >> tempHouse.bedrooms;
		houseInfo >> tempHouse.baths;
		houseInfo >> tempHouse.garages;
		houseInfo >> tempHouse.year;
		houseInfo >> tempHouse.sqrfootage;
		houseInfo >> tempHouse.price;
		houseInfo >> tempHouse.taxes;
		houseInfo >> tempHouse.isSold;
		tempHouse.style = static_cast<HouseStyles>(styleInt); //makes the enum house style from a int to a string
		if (tempHouse.isSold == 1) { //uses the bool to make the house sold or for sale
			tempHouse.isSold = true;
		}

		else {
			tempHouse.isSold = false;
		}

		houseData.push_back(tempHouse); //adds all data to the vesto
		++numOfHouses; //add to the numOfHouses
	}

	houseInfo.close(); //closes the input file
	sortHouse(houseData); //calls sort function
	result = 1; 

	return result;
}

void sortHouse(vector<House>& houseData) {
	int i;
	int j;
	House tempHouse; //used to hold temp data

	for (i = 0; i < houseData.size() - 1; i++) { //uses bubble sort to sort data
		for (j = 0; j < houseData.size() - i - 1; j++) {
			if (houseData[j].ID > houseData[j + 1].ID) {
				tempHouse = houseData[j];
				houseData[j] = houseData[j + 1];
				houseData[j + 1] = tempHouse;
			}
		}
	}
}

int menu(int option) {
	do { //displays menu options and will only accept input 1-5
		cout << left << setw(10) << "Menu of choices" << endl;
		cout << setfill('+') << setw(30) << "" << endl;
		cout << "1. Find a house by ID" << endl;
		cout << "2. Mark a house as sold" << endl;
		cout << "3. Display all houses for sale" << endl;
		cout << "4. Display all sold houses" << endl;
		cout << "5. Exit the program" << endl;
		cout << endl;
		cin >> option;
	} while (!(option >= 1 && option <= 5));

	return option;
}

int findaHouse(vector<House> houseData, int ID) {
	int low = 0;
	int high = houseData.size() - 1; //makes the high of the vector the max ammount of the inputs in the vector
	int mid = 0;
	string style;
	string status;

	while (low <= high) {
		mid = low + (high - low) / 2; //finds the mid of the vector

		if (houseData[mid].ID == ID) { //uses binary search to find a house and displays data of the house
			cout << setfill(' ') << setw(8) << "ID" << left << setw(8) << left << "Style" << setw(8) << left << "Beds" << setw(8) << left << "Baths" << setw(8) << left << "Garages" << setw(8) << left << "Year" << setw(8) << left << "SqFoot" << setw(8) << left << "Price" << setw(8) << left << "Taxes" << setw(8) << left << "Status" << endl;
			cout << setfill('=') << setw(80) << "" << endl;
			style = outputStyle(houseData[mid].style); // calls function to find the short hand word for the style

			if (!houseData[mid].isSold) { // converts numbers to sold or for sale
				status = "For sale";
			}

			else {
				status = "Sold";
			}

			cout << setfill(' ') << setw(8) << left << houseData[mid].ID << setw(8) << left << style << setw(8) << left << houseData[mid].bedrooms << setw(8) << left << houseData[mid].baths << setw(8) << left << houseData[mid].garages << setw(8) << left << houseData[mid].year << setw(8) << left << houseData[mid].sqrfootage << setw(8) << left << houseData[mid].price << setw(8) << left << houseData[mid].taxes << setw(8) << left << status << endl;

			return 1;
		}

		if (houseData[mid].ID < ID) { //moves the low or high to find the search
			low = mid + 1;
		}

		else {
			high = mid - 1; 
		}
	}
	 
	return -1; //fails if cant find
}

void forsaleHouses(vector<House> houseData) {
	int i;
	string style;

	cout << setfill(' ') << setw(8) << "ID" << left << setw(8) << left << "Style" << setw(8) << left << "Beds" << setw(8) << left << "Baths" << setw(8) << left << "Garages" << setw(8) << left << "Year" << setw(8) << left << "SqFoot" << setw(8) << left << "Price" << setw(8) << left << "Taxes" << setw(8) << left << "Status" << endl;
	cout << setfill('=') << setw(80) << "" << endl;

	for (i = 0; i < houseData.size(); i++) { //displays for sale houses 
		if (!houseData[i].isSold) {
			style = outputStyle(houseData[i].style); //finds the short term of the style
			cout << setfill(' ') << setw(8) << left << houseData[i].ID << setw(8) << left << style << setw(8) << left << houseData[i].bedrooms << setw(8) << left << houseData[i].baths << setw(8) << left << houseData[i].garages << setw(8) << left << houseData[i].year << setw(8) << left << houseData[i].sqrfootage << setw(8) << left << houseData[i].price << setw(8) << left << houseData[i].taxes << setw(8) << left << "For sale" << endl;
		}
	}

	cout << endl;
}

int sellaHouse(vector<House>& houseData, int ID) {
	int low = 0;
	int high = houseData.size() -1; //sets the high as the max num of vectors in house
	int mid = 0;

	while (low <= high) { //finds the ID by binary search 
		mid = low + (high - low) / 2;

		if (houseData[mid].ID == ID) {
			houseData[mid].isSold = true; //marks a house as sold
			return 1;
		}

		if (houseData[mid].ID < ID) {
			low = mid + 1;
		}

		else {
			high = mid - 1;
		}
	}

	return -1; //fails if cant find
}

int soldHousesByStyle(vector<House> houseData, int style) {
	int i;

	cout << setfill(' ') << setw(8) << left << "ID" << setw(8) << left << "Beds" << setw(8) << left << "Baths" << setw(8) << left << "Garages" << setw(8) << left << "Year" << setw(8) << left << "SqFoot" << setw(8) << left << "Price" << setw(8) << left << "Taxes" << setw(8) << left << "Status" << endl;
	cout << setfill('=') << setw(80) << "" << endl;

	do { //will only accept input 1-5
		if (style < 1 || style > 5) {

			return -1;
		}

		for (i = 0; i < houseData.size(); i++) { //displays the sold house by style
			if (houseData[i].style == style && houseData[i].isSold) {
				cout << setfill(' ') << setw(8) << left << houseData[i].ID << setw(8) << left << houseData[i].bedrooms << setw(8) << left << houseData[i].baths << setw(8) << left << houseData[i].garages << setw(8) << left << houseData[i].year << setw(8) << left << houseData[i].sqrfootage << setw(8) << left << houseData[i].price << setw(8) << left << houseData[i].taxes << setw(8) << left << "Sold" << endl;
			}
		}
	} while (style == (style > 1 && style < 5));

	cout << endl;
	return 1;
}

string outputStyle(HouseStyles style) {
	switch (style) { //returns appropriate short hand for the style of house
	case TUDOR: return "TUD";
	case FARMHOUSE: return "FAR";
	case CRAFTMAN: return "CRA";
	case COLONIAL: return "COL";
	case MODERN: return "MOD";
	default: return "UNK";
	}
}