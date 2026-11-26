# Reflection

## 1. Why each algorithm fits its module

**A. Insertion Sort (Live Auction Monitor).** Bids arrive almost in order, so each new bid only has to move a few positions to the left. The inner loop stops early, which makes the cost close to O(n) on nearly sorted data, instead of O(n^2). It also sorts in place and is stable, so equal bids keep their arrival order.

**B. Selection Sort (Top-K Bid Finder).** Each pass finds the maximum of the unsorted part and puts it at the front, so after k passes the top k bids are already in place. It needs at most n-1 swaps and no extra memory, which is useful when moving a Bid struct is expensive.

**C. Interchange Sort (Price Anomaly Validator).** The batches have at most 50 records, so O(n^2) means about 1,250 comparisons at most, which is negligible. The code is short and easy to verify, and it can count the swaps directly, so a simple and obviously correct tool is better than a fast but complex one.

**D. Bubble Sort with early stop (Stabilization Detector).** A pass that makes no swap proves the data is already sorted. The swapped flag turns this into the answer: if the first pass has no swaps the stream is STABLE, and the algorithm stops after one pass with n-1 comparisons, which is O(n) in the best case.

**E. Quick Sort (Full Historical Sorter).** For millions of records, O(n log n) on average is required, while the quadratic algorithms would take far too long. Quick sort sorts in place and has good cache behavior. Median-of-three avoids the bad pivots that appear on sorted or reversed input.

## 2. Measured runtime of Quick Sort on 100,000 records

About 39 ms on my machine and show by screenshot_runtime.png.

## 3. One bug I encountered

While running the program I got the message "Cannot open test_data/small.txt". The program uses a relative path, so it only works when it is started from the folder that contains the test_data folder. I found the cause by checking the current directory with pwd and listing the files with ls. I fixed it by running the program from the project folder. The file paths can also be given as command line arguments, so the program works from any folder.

## 4. Three prompts I sent to the LLM

1. "Give me 5 edge-case test inputs I should consider when testing a sorting function on structs with floating-point keys." — Green
2. "Compare Lomuto vs Hoare partition for quicksort. Which produces fewer swaps on average and why?" — Green
3. "Explain why insertion sort is efficient on nearly-sorted input." — Green

## 5. Worst case of Quick Sort with median-of-three pivot

The worst case is still O(n^2). Median-of-three does not change the worst-case bound, it only makes it much less likely. For sorted and reversed input, the middle element becomes the pivot and the split is balanced, so those common cases are now O(n log n). But a specially built input (an adversarial "median-of-three killer" sequence) can still force the pivot to be among the smallest or largest elements at every step. Then the partitions have sizes n-1 and 0, the recursion depth is n, and the total work is n + (n-1) + ... + 1 = O(n^2). To guarantee O(n log n) one would need a different strategy, such as a random pivot, median of medians, or switching to heap sort when the recursion gets too deep.
