#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Weather Record ADT
class WeatherRecord {
public:
    string date;   
    string city;
    double temperature;

    WeatherRecord(string d = "", string c = "", double t = -9999) {
        date = d;
        city = c;
        temperature = t;
    }
};

// Weather Storage System
class WeatherStorage {
private:
    vector<string> cities;          
    vector<int> years;              
    vector<vector<double>> records; 
    const double SENTINEL = -9999;  // missing value

public:
    // constructor
    WeatherStorage(vector<int> y, vector<string> c) {
        years = y;
        cities = c;
        // initialize whole 2D array with sentinel values
        records.resize(years.size(), vector<double>(cities.size(), SENTINEL));
    }

    // insert new temperature
    void insert(int year, string city, double temp) {
        int row = getYearIndex(year);
        int col = getCityIndex(city);
        if (row != -1 && col != -1) {
            records[row][col] = temp;
            cout << "Inserted: " << city << " (" << year << ") -> " << temp << "°C\n";
        } else {
            cout << "Invalid city or year!\n";
        }
    }

    // delete record
    void deleteRecord(int year, string city) {
        int row = getYearIndex(year);
        int col = getCityIndex(city);
        if (row != -1 && col != -1) {
            records[row][col] = SENTINEL;
            cout << "Deleted record of " << city << " in " << year << endl;
        }
    }

    // retrieve record
    void retrieve(int year, string city) {
        int row = getYearIndex(year);
        int col = getCityIndex(city);
        if (row != -1 && col != -1) {
            if (records[row][col] != SENTINEL) {
                cout << "Temperature of " << city << " in " << year << " : " 
                     << records[row][col] << "°C\n";
            } else {
                cout << "No data available for " << city << " in " << year << endl;
            }
        }
    }

    // row major traversal
    void rowMajorAccess() {
        cout << "\nRow-Major Traversal (Year-wise):\n";
        for (int i = 0; i < years.size(); i++) {
            cout << "Year " << years[i] << ": ";
            for (int j = 0; j < cities.size(); j++) {
                cout << cities[j] << "=" << records[i][j] << " ";
            }
            cout << endl;
        }
    }

    // column major traversal
    void columnMajorAccess() {
        cout << "\nColumn-Major Traversal (City-wise):\n";
        for (int j = 0; j < cities.size(); j++) {
            cout << "City " << cities[j] << ": ";
            for (int i = 0; i < years.size(); i++) {
                cout << years[i] << "=" << records[i][j] << " ";
            }
            cout << endl;
        }
    }

    // sparse data
    void handleSparseData() {
        cout << "\nSparse Data Representation:\n";
        for (int i = 0; i < years.size(); i++) {
            for (int j = 0; j < cities.size(); j++) {
                if (records[i][j] != SENTINEL) {
                    cout << "(" << years[i] << ", " << cities[j] << ") = " 
                         << records[i][j] << endl;
                }
            }
        }
    }

    // complexity analysis
    void analyzeComplexity() {
        cout << "\nComplexity Analysis:\n";
        cout << "Insert: O(1)\n";
        cout << "Delete: O(1)\n";
        cout << "Retrieve: O(1)\n";
        cout << "Row/Column Traversal: O(n*m)\n";
        cout << "Space: O(n*m) for dense array, reduced in sparse.\n";
    }

private:
    // find index of year
    int getYearIndex(int year) {
        for (int i = 0; i < years.size(); i++) {
            if (years[i] == year) return i;
        }
        return -1;
    }

    // find index of city
    int getCityIndex(string city) {
        for (int j = 0; j < cities.size(); j++) {
            if (cities[j] == city) return j;
        }
        return -1;
    }
};

// main function
int main() {
    vector<int> years = {2023, 2024, 2025};
    vector<string> cities = {"Delhi", "Mumbai", "Chennai"};

    WeatherStorage ws(years, cities);

    // inserting some data
    ws.insert(2023, "Delhi", 32.5);
    ws.insert(2023, "Mumbai", 29.1);
    ws.insert(2024, "Chennai", 34.0);

    // retrieve and delete
    ws.retrieve(2023, "Delhi");
    ws.deleteRecord(2023, "Mumbai");

    // display
    ws.rowMajorAccess();
    ws.columnMajorAccess();
    ws.handleSparseData();
    ws.analyzeComplexity();

    // student info
    cout << "\nName = Aamir" << endl;
    cout << "Roll No. = 2401730238" << endl;

    return 0;
}
