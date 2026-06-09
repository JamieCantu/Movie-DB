// File Name: main.cpp
//
// Author: Jamie Cantu
// Collaborators: None
// Date: 9/17/2023
// Assignment Number: 2
// CS 2308 Fall 2023
//
// This program simulates a movie database and allows the user
// to interact with a menu.

#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

struct Movie {
    int id;
    string name;
    string releaseDate;
    double rating;
};

//************************************************************************
// displayMenu: displays the users menu options.
//************************************************************************
void displayMenu(){
    cout << "\nMenu\n"
         << "1. Display movies sorted by id\n"
         << "2. Display movies sorted by release date, then rating\n"
         << "3. Lookup a release date given a name\n"
         << "4. Lookup a movie by id\n"
         << "5. Quit the Program\n"
         << "Enter your choice:\n";
}

//************************************************************************
// displayMovies: displays the movies in the array
// movies is the array that holds the movies and their information
// SIZE is the size of the array
//************************************************************************
void displayMovies(Movie movies[], int SIZE) {
    cout << left
         << setw(3) << "ID"
         << setw(26) << "Name"
         << setw(12) << "Date"
         << "Rating"
         << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << left
             << setw(3) << movies[i].id
             << setw(26) << movies[i].name
             << setw(12) << movies[i].releaseDate
             << fixed << setprecision(1) << movies[i].rating
             << endl;
    }
}

//************************************************************************
// readMovies: reads the movies and their information from the file into
//            the array, and adjusts the size
// in is the file being read
// movies is the array holding the movies and their info
// size is the size of the array
//************************************************************************
void readMovies(ifstream& in, Movie movies[], int& size) {
    string line1, line2, line3, line4, line5;
    
    int total = 1;
    string line;
    while (getline(in, line)) {
            total+=1;
    }
    size = total / 5;
    // Creates a running total of lines from the file and calculates
    // movies array size while accounting for whitespace
    
    // Reset the read position to the beginning of the file
    in.clear(); // Clear any error flags
    in.seekg(0, ios::beg);
    
    for (int i = 0; i < size; i++) {
        getline(in, line1);
        movies[i].id = stoi(line1);
        
        getline(in, line2);
        movies[i].name = line2;
        
        getline(in, line3);
        movies[i].releaseDate = line3;
        
        getline(in, line4);
        movies[i].rating = stod(line4);
        
        getline(in, line5);
    }
}

//************************************************************************
// linearSearchByName: linear searches the movie array for the movie
//                    matching the target name
// movies is the array holding the movies and their info
// SIZE is the size of the array
// targetName is the movie name the user would like to search for
// returns: i, the index of the movie with the matching name
//         -1, if there is not a movie name to match the target name
//************************************************************************
int linearSearchByName(Movie movies[], int SIZE, string targetName) {
    
    for (int i = 0; i < SIZE; i++) {
        if (movies[i].name == targetName) {
            return i;
        }
    }
    
    return -1;
}

//************************************************************************
// binarySearchById: binary searches the movie array for the movie with an
//                  id matching the target id from the user
// movies is the array holding the movies and their info
// SIZE is the size of the array
// targetId is the movie id the user would like to search for
// returns: middle, the index of the movie with the matching id
//         -1, if there is id matching the target id
//************************************************************************
int binarySearchById(Movie movies[], int SIZE, int targetId) {
    int first = 0,
        last = SIZE - 1,
        middle;
        
    while (first <= last) {
            
        middle = (first + last) / 2;
            
        if (movies[middle].id == targetId) {
            return middle;
        }
        else if (targetId < movies[middle].id) {
            last = middle - 1;
        }
        else {
            first = middle + 1;
        }
    }
    return -1;
}

//************************************************************************
// sortById: sorts the movies by their id in ascending order using
//          selection sort
// movies is the array holding the movies and their info
// SIZE is the size of the array
//************************************************************************
void sortById(Movie movies[], const int SIZE){
    int indexSmallest;
    // Temporary variables for swap
    int tempID;
    string tempName;
    string tempDate;
    double tempRating;
    
    for (int i = 0; i < (SIZE - 1); ++i) {
        
        indexSmallest = i;
        // Find index of smallest remaining element
        for (int j = (i + 1); j < SIZE; ++j) {
            if (movies[j].id < movies[indexSmallest].id) {
                indexSmallest = j;
            }
        }
        // Swap movies[i] and movies[indexSmallest]
        tempID = movies[i].id;
        movies[i].id = movies[indexSmallest].id;
        movies[indexSmallest].id = tempID;
        
        tempName = movies[i].name;
        movies[i].name = movies[indexSmallest].name;
        movies[indexSmallest].name = tempName;
        
        tempDate = movies[i].releaseDate;
        movies[i].releaseDate = movies[indexSmallest].releaseDate;
        movies[indexSmallest].releaseDate = tempDate;
        
        tempRating = movies[i].rating;
        movies[i].rating = movies[indexSmallest].rating;
        movies[indexSmallest].rating = tempRating;
    }
}

//************************************************************************
// sortByDateRating: sorts the movies by the date from (older to newer),
//                  if two dates are the same it sorts those movies by
//                  their ratings in descending order using selection
//                  sort
// movies is the array holding the movies and their info
// SIZE is the size of the array
//************************************************************************
void sortByDateRating(Movie movies[], int SIZE){
    int indexSmallest;
    // Temporary variables for swap
    int tempID;
    string tempName;
    string tempDate;
    double tempRating;
    
    for (int i = 0; i < (SIZE - 1); ++i) {
        
        indexSmallest = i;
        // Find index of smallest remaining element
        for (int j = (i + 1); j < SIZE; ++j) {
            if (movies[j].releaseDate < movies[indexSmallest].releaseDate) {
                indexSmallest = j;
            }
            else if (movies[j].releaseDate == movies[indexSmallest].releaseDate)
            {
                if (movies[j].rating > movies[indexSmallest].rating) {
                    indexSmallest = j;
                }
            }
        }
        // Swap movies[i].id and movies[indexSmallest].id
        tempID = movies[i].id;
        movies[i].id = movies[indexSmallest].id;
        movies[indexSmallest].id = tempID;
        
        tempName = movies[i].name;
        movies[i].name = movies[indexSmallest].name;
        movies[indexSmallest].name = tempName;
        
        tempDate = movies[i].releaseDate;
        movies[i].releaseDate = movies[indexSmallest].releaseDate;
        movies[indexSmallest].releaseDate = tempDate;
        
        tempRating = movies[i].rating;
        movies[i].rating = movies[indexSmallest].rating;
        movies[indexSmallest].rating = tempRating;
    }
}

int main() {
    string file;
    ifstream infile;

    cout << "Filename: ";
    cin >> file;
    
    infile.open(file);
    int size = 100;
    
    Movie moviesArr[size];
    readMovies(infile, moviesArr, size);
    
    int input;
    displayMenu();
    cin >> input;
    
    while (input != 5){
        if (input == 1) {
            sortById(moviesArr, size);
            displayMovies(moviesArr, size);
            displayMenu();
        }
        else if (input == 2) {
            sortByDateRating(moviesArr, size);
            displayMovies(moviesArr, size);
            displayMenu();
        }
        else if (input == 3) {
            string name;
            int targetIndex;
            cout << "Please enter a movie name:";
            cin >> ws;
            getline(cin, name);
            
            targetIndex = linearSearchByName(moviesArr, size, name);
            
            if (targetIndex == -1) {
                cout << "\nNo movie found with name: "
                     << name << endl;
            }
            else {
                cout << "\nRelease date of '"
                     << name << "' is "
                     << moviesArr[targetIndex].releaseDate
                     << endl;
            }
            displayMenu();
        }
        else if (input == 4) {
            int id, targetIndex;
            cout << "Please enter a movie id:";
            cin >> id;
            
            sortById(moviesArr, size);
            targetIndex = binarySearchById(moviesArr, size, id);
            
            if (targetIndex == -1) {
                cout << "\nNo movie found with id: " << id << endl;
            }
            else {
                cout << endl;
                cout << left
                     << setw(3) << "ID"
                     << setw(26) << "Name"
                     << setw(12) << "Date"
                     << "Rating"
                     << endl;
                
                cout << left
                     << setw(3) << moviesArr[targetIndex].id
                     << setw(26) << moviesArr[targetIndex].name
                     << setw(12) << moviesArr[targetIndex].releaseDate
                     << fixed << setprecision(1)
                     << moviesArr[targetIndex].rating
                     << endl;
            }
            displayMenu();
        }
        else {
            cout << "Please enter 1, 2, 3, 4, or 5:" << endl;
        }
        cin >> input;
    }
    
    cout << "Exiting the program..." << endl;
    return 0;
}
