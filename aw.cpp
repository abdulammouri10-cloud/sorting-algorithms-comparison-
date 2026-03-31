#include <bits/stdc++.h>
using namespace std;

using namespace std::chrono;

// Generate dataset and save to CSV
void generateCSV(const string &filename, size_t n)
{
    ofstream file(filename);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 1000000);

    for (size_t i = 0; i < n; ++i)
    {
        file << dis(gen);
        if (i != n - 1)
            file << ",";
    }
    file.close();
}

// Check if file exists
bool fileExists(const string &filename)
{
    ifstream file(filename);
    return file.good();
}

// Read CSV into vector
vector<int> readCSV(const string &filename)
{
    vector<int> data;
    ifstream file(filename);
    string val;

    while (getline(file, val, ','))
    {
        data.push_back(stoi(val));
    }
    return data;
}

// Bubble Sort with timeout
bool bubbleSort(vector<int> &arr, int timeout_sec)
{
    auto start = high_resolution_clock::now();
    size_t n = arr.size();

    for (size_t i = 0; i < n; ++i)
    {
        for (size_t j = 0; j < n - i - 1; ++j)
        {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }

        auto now = high_resolution_clock::now();
        if (duration_cast<seconds>(now - start).count() > timeout_sec)
            return false;
    }
    return true;
}

// Insertion Sort with timeout
bool insertionSort(vector<int> &arr, int timeout_sec)
{
    auto start = high_resolution_clock::now();
    size_t n = arr.size();

    for (size_t i = 1; i < n; ++i)
    {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;

        auto now = high_resolution_clock::now();
        if (duration_cast<seconds>(now - start).count() > timeout_sec)
            return false;
    }
    return true;
}

// Merge Sort
void merge(vector<int> &arr, int l, int m, int r)
{
    vector<int> left(arr.begin() + l, arr.begin() + m + 1);
    vector<int> right(arr.begin() + m + 1, arr.begin() + r + 1);

    int i = 0, j = 0, k = l;
    while (i < left.size() && j < right.size())
    {
        if (left[i] <= right[j])
            arr[k++] = left[i++];
        else
            arr[k++] = right[j++];
    }
    while (i < left.size())
        arr[k++] = left[i++];
    while (j < right.size())
        arr[k++] = right[j++];
}

bool mergeSortUtil(vector<int> &arr, int l, int r, time_point<high_resolution_clock> start, int timeout_sec)
{
    if (l >= r)
        return true;

    auto now = high_resolution_clock::now();
    if (duration_cast<seconds>(now - start).count() > timeout_sec)
        return false;

    int m = l + (r - l) / 2;
    if (!mergeSortUtil(arr, l, m, start, timeout_sec))
        return false;
    if (!mergeSortUtil(arr, m + 1, r, start, timeout_sec))
        return false;
    merge(arr, l, m, r);
    return true;
}

bool mergeSort(vector<int> &arr, int timeout_sec)
{
    auto start = high_resolution_clock::now();
    return mergeSortUtil(arr, 0, arr.size() - 1, start, timeout_sec);
}

// Quick Sort
int partition(vector<int> &arr, int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; ++j)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int> &arr, int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Measure time
void measureSort(const string &name, vector<int> data, bool (*sortFunc)(vector<int> &, int), int timeout = 40)
{
    auto start = high_resolution_clock::now();
    bool completed = sortFunc(data, timeout);
    auto end = high_resolution_clock::now();

    double duration = duration_cast<milliseconds>(end - start).count() / 1000.0;

    if (completed)
        cout << name << " completed in " << duration << " seconds\n";
    else
        cout << name << " stopped (timeout) after " << duration << " seconds\n";
}

void measureQuickSort(const string &name, vector<int> data)
{
    auto start = high_resolution_clock::now();
    quickSort(data, 0, data.size() - 1);
    auto end = high_resolution_clock::now();

    double duration = duration_cast<milliseconds>(end - start).count() / 1000.0;
    cout << name << " completed in " << duration << " seconds\n";
}

int main()
{
    string file10k = "data_10k.csv";
    string file1m = "data_1m.csv";

    if (!fileExists(file10k))
    {
        cout << "Generating 10K dataset...\n";
        generateCSV(file10k, 10000);
    }

    if (!fileExists(file1m))
    {
        cout << "Generating 1M dataset...\n";
        generateCSV(file1m, 1000000);
    }

    vector<int> data10k = readCSV(file10k);
    vector<int> data1m = readCSV(file1m);

    cout << "\n--- 10K DATASET ---\n";
    measureSort("Bubble Sort", data10k, bubbleSort);
    measureSort("Insertion Sort", data10k, insertionSort);
    measureSort("Merge Sort", data10k, mergeSort);
    measureQuickSort("Quick Sort", data10k);

    cout << "\n--- 1M DATASET ---\n";
    measureSort("Bubble Sort", data1m, bubbleSort);
    measureSort("Insertion Sort", data1m, insertionSort);
    measureSort("Merge Sort", data1m, mergeSort);
    measureQuickSort("Quick Sort", data1m);

    return 0;
}
