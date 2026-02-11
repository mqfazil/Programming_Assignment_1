#include <iostream>
#include <cstdlib>   // for rand()
#include <ctime>     // for time()
#include <iomanip>   // for setw() and formatting

using namespace std;

// Function to simulate memory allocation
void userMemoryAllocation() {
    const int TOTAL_PAGES = 100;     // Total Pages
    const int PAGE_SIZE = 160;       // 160 MB per page
    const int PROCESS_UNIT = 80;     // Each random number represents 80 MB
    const int START_ADDRESS = 2000;  // Starting address
    int memory[TOTAL_PAGES] = {0};   // Array to store process IDs
    int currentPage = 0;             // Keeps track of used pages
    int currentAddress = START_ADDRESS;
    int processId = 1;

    cout << left << setw(12) << "Process Id"
         << setw(20) << "Starting Address"
         << setw(20) << "Process Size(MB)"
         << setw(18) << "Unused Space(MB)" << endl;

    cout << "--------------------------------------------------------------------------" << endl;

    srand(time(0));  // Seed random number generator

    // Keep creating processes until memory is full
    while (currentPage < TOTAL_PAGES) {

        int randomNumber = rand() % 30 + 1;  // 1 to 30
        int processSize = randomNumber * PROCESS_UNIT;  // Size in MB

        // Calculate number of pages needed (round up)
        int pagesNeeded = processSize / PAGE_SIZE;
        if (processSize % PAGE_SIZE != 0) {
            pagesNeeded++;  // round up
        }

        // Check if enough space is left
        if (currentPage + pagesNeeded > TOTAL_PAGES) {
            break;  // No more space
        }

        // Calculate total allocated size
        int allocatedSize = pagesNeeded * PAGE_SIZE;

        // Calculate unused space
        int unusedSpace = allocatedSize - processSize;

        // Store process ID in memory pages
        for (int i = 0; i < pagesNeeded; i++) {
            memory[currentPage + i] = processId;
        }

        // Print report line
        cout << left << setw(12) << processId
             << setw(20) << currentAddress
             << setw(20) << processSize
             << setw(18) << unusedSpace << endl;

        // Update address and page counter
        currentAddress += allocatedSize;
        currentPage += pagesNeeded;
        processId++;
    }

    cout << "\nMemory is full. Simulation finished.\n";
}

int main() {
    userMemoryAllocation();
    return 0;
}