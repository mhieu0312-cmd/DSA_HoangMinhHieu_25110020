#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
using namespace std;
using namespace std::chrono;

struct Bid {
    string bidderId;
    double amount;
    long long timestamp;
    int auctionId;
};

void printBids(const vector<Bid>& bids, size_t limit = 10) {
    for (size_t index = 0; index < min(bids.size(), limit); ++index)
        cout << "[" << bids[index].bidderId << "] $" << bids[index].amount
             << " @ " << bids[index].timestamp << "\n";
    if (bids.size() > limit) cout << "... (" << bids.size() << " total)\n";
}

bool loadBids(const string& filePath, vector<Bid>& loadedBids) {
    ifstream inputFile(filePath);
    if (!inputFile) return false;
    Bid currentBid;
    while (inputFile >> currentBid.bidderId >> currentBid.amount
                     >> currentBid.timestamp >> currentBid.auctionId)
        loadedBids.push_back(currentBid);
    return true;
}

bool isLowerBid(const Bid& firstBid, const Bid& secondBid) {
    if (firstBid.amount != secondBid.amount)
        return firstBid.amount < secondBid.amount;
    return firstBid.timestamp < secondBid.timestamp;
}

bool isSortedAscending(const vector<Bid>& bids) {
    for (size_t index = 1; index < bids.size(); ++index)
        if (isLowerBid(bids[index], bids[index - 1])) return false;
    return true;
}

void insertionSort(vector<Bid>& bids) {
    for (size_t currentIndex = 1; currentIndex < bids.size(); ++currentIndex) {
        Bid bidToInsert = bids[currentIndex];
        int compareIndex = (int)currentIndex - 1;
        while (compareIndex >= 0 && isLowerBid(bidToInsert, bids[compareIndex])) {
            bids[compareIndex + 1] = bids[compareIndex];
            --compareIndex;
        }
        bids[compareIndex + 1] = bidToInsert;
    }
}

void selectionSort(vector<Bid>& bids) {
    for (size_t startIndex = 0; startIndex + 1 < bids.size(); ++startIndex) {
        size_t maxIndex = startIndex;
        for (size_t scanIndex = startIndex + 1; scanIndex < bids.size(); ++scanIndex) {
            if (isLowerBid(bids[maxIndex], bids[scanIndex]))
                maxIndex = scanIndex;
        }
        if (maxIndex != startIndex)
            swap(bids[startIndex], bids[maxIndex]);
    }
}

void interchangeSort(vector<Bid>& bids) {
    int swapCount = 0;
    for (size_t firstIndex = 0; firstIndex + 1 < bids.size(); ++firstIndex) {
        for (size_t secondIndex = firstIndex + 1; secondIndex < bids.size(); ++secondIndex) {
            if (bids[firstIndex].amount > bids[secondIndex].amount) {
                swap(bids[firstIndex], bids[secondIndex]);
                ++swapCount;
            }
        }
    }
    cout << "Total swaps: " << swapCount << "\n";
}

bool bubbleSortEarlyStop(vector<Bid>& bids) {
    bool isStable = true;
    for (size_t passNumber = 0; passNumber + 1 < bids.size(); ++passNumber) {
        bool swappedInThisPass = false;
        for (size_t index = 0; index + 1 < bids.size() - passNumber; ++index) {
            if (bids[index].amount > bids[index + 1].amount) {
                swap(bids[index], bids[index + 1]);
                swappedInThisPass = true;
            }
        }
        if (passNumber == 0 && swappedInThisPass) isStable = false;
        if (!swappedInThisPass) break;
    }
    if (isStable) cout << "STABLE\n";
    else cout << "UNSTABLE\n";
    return isStable;
}

void moveMedianOfThreeToEnd(vector<Bid>& bids, int lowIndex, int highIndex) {
    int middleIndex = lowIndex + (highIndex - lowIndex) / 2;
    if (isLowerBid(bids[middleIndex], bids[lowIndex]))
        swap(bids[middleIndex], bids[lowIndex]);
    if (isLowerBid(bids[highIndex], bids[lowIndex]))
        swap(bids[highIndex], bids[lowIndex]);
    if (isLowerBid(bids[highIndex], bids[middleIndex]))
        swap(bids[highIndex], bids[middleIndex]);
    swap(bids[middleIndex], bids[highIndex]);
}

int partitionBids(vector<Bid>& bids, int lowIndex, int highIndex) {
    moveMedianOfThreeToEnd(bids, lowIndex, highIndex);
    Bid pivotBid = bids[highIndex];
    int lastSmallerIndex = lowIndex - 1;
    for (int scanIndex = lowIndex; scanIndex < highIndex; ++scanIndex) {
        if (isLowerBid(bids[scanIndex], pivotBid)) {
            ++lastSmallerIndex;
            swap(bids[lastSmallerIndex], bids[scanIndex]);
        }
    }
    int pivotFinalIndex = lastSmallerIndex + 1;
    swap(bids[pivotFinalIndex], bids[highIndex]);
    return pivotFinalIndex;
}

void quickSort(vector<Bid>& bids, int lowIndex, int highIndex) {
    if (lowIndex >= highIndex) return;
    int pivotIndex = partitionBids(bids, lowIndex, highIndex);
    quickSort(bids, lowIndex, pivotIndex - 1);
    quickSort(bids, pivotIndex + 1, highIndex);
}

void quickSortWrapper(vector<Bid>& bids) {
    if (bids.empty()) return;
    quickSort(bids, 0, (int)bids.size() - 1);
}

int main(int argc, char* argv[]) {
    string smallFilePath = "test_data/small.txt";
    string largeFilePath = "test_data/large.txt";
    if (argc > 1) smallFilePath = argv[1];
    if (argc > 2) largeFilePath = argv[2];

    vector<Bid> smallBids;
    if (!loadBids(smallFilePath, smallBids)) {
        cout << "Cannot open " << smallFilePath << "\n";
        return 1;
    }

    cout << "Task A: Insertion sort\n";
    vector<Bid> insertionBids = smallBids;
    insertionSort(insertionBids);
    printBids(insertionBids);

    cout << "Task B: Selection sort, top 3\n";
    vector<Bid> selectionBids = smallBids;
    selectionSort(selectionBids);
    printBids(selectionBids, 3);

    cout << "Task C: Interchange sort\n";
    vector<Bid> interchangeBids = smallBids;
    interchangeSort(interchangeBids);
    printBids(interchangeBids);

    cout << "Task D: Bubble sort early stop\n";
    vector<Bid> alreadySortedBids = insertionBids;
    vector<Bid> reversedBids = insertionBids;
    reverse(reversedBids.begin(), reversedBids.end());
    cout << "Sorted input: ";
    bubbleSortEarlyStop(alreadySortedBids);
    cout << "Reversed input: ";
    bubbleSortEarlyStop(reversedBids);

    cout << "Task E: Quick sort\n";
    vector<Bid> largeBids;
    if (!loadBids(largeFilePath, largeBids)) {
        cout << "Cannot open " << largeFilePath << "\n";
        return 1;
    }
    auto startTime = high_resolution_clock::now();
    quickSortWrapper(largeBids);
    auto endTime = high_resolution_clock::now();
    cout << "Time: " << duration_cast<milliseconds>(endTime - startTime).count() << " ms\n";
    if (isSortedAscending(largeBids)) cout << "Sorted: yes\n";
    else cout << "Sorted: no\n";
    return 0;
}
