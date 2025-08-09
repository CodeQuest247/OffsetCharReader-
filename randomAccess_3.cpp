#include <iostream>
#include <fstream>
#include <cctype> // for toupper
using namespace std;

int main() {
    // opens the file proverb.txt for input (reading)
    fstream inFile("proverb.txt", ios::in); // Open the file for reading
    if (!inFile) {
        cerr << "Error: Could not open file." << endl;
        return 1; // exit program with an error if the file cannot be opened 
    }

    long offset; // to store how many bytes the user wants to move (should be negative in this case)
    char ch; // to store character read from the file 
    char more; // to ask the user if they want to continue 

    // Move file pointer to end to get the total file size
    inFile.seekg(0, ios::end); // go to the end of the file 
    long file_size = inFile.tellg(); // Get the current byte position = total size 

    cout << "The file has " << file_size << " bytes." << endl;
    cout << "You may enter offsets between -" << file_size << " and -1." << endl;

    do {
        long new_pos;

        // Ask user for a valid offset from the end
        do {
            cout << "Enter an offset from the END of the file (negative number): ";
            cin >> offset;

            new_pos = file_size + offset; // calculate position from beginning

            // Check if new position is valid (within file bounds)
            if (offset >= 0 || new_pos < 0 || new_pos >= file_size) {
                cout << "Invalid offset. That goes outside the file. Please enter a valid negative offset.\n";
            }
        } while (offset >= 0 || new_pos < 0 || new_pos >= file_size); // repeat if offset is invalid

        inFile.clear(); // clear any flags before seeking
        inFile.seekg(offset, ios::end); // Move read pointer by offset from end of file

        // Get the current read position
        long current_pos = inFile.tellg();
        cout << "The read position is currently at byte " << current_pos << endl;

        inFile.get(ch); // try to read character

        // Check if read was successful
        if (inFile.fail()) {
            cout << "Could not read character at that offset. Try again.\n";
            inFile.clear(); // clear fail flag
            continue; // don't ask to repeat, force re-entry
        }

        cout << "✅ The character read is '" << ch << "'" << endl;

        // Ask if user wants to try another offset
        cout << "If you would like to input another offset enter a Y: ";
        cin >> more;

    } while (toupper(more) == 'Y');

    inFile.close(); // Close the file
    return 0;
}

// I would need to enter negative offsets to get characters from the proverb...
// so that the offset would move the pointer position backwards in the string. 