#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cstdint>
#include <cmath>

using namespace std;

bool readPGM(string& nume_fisier, vector<vector<uint8_t>>& image, int& latime, int& inaltime, int& maxVal) {
    ifstream file(nume_fisier);
    if (!file.is_open()) {
        cerr << "Nu s-a putut deschide fisierul" << nume_fisier << endl;
        return false;
    }

    string line;

    //Citire magic number
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        if (line != "P2") {
            cerr << "Fisierul nu este de tip PGM-P2" << endl;
            return false;
        }
        break;
    }

    //Citire latime and inaltime
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream iss(line); //Trateaza un sir de caractere ca pe un flux de intrare
        if (!(iss >> latime >> inaltime)) {
            cerr << "Nu s-a putut citi latime si/sau inaltime" << endl;
            return false;
        }
        break;
    }

    // Citire max value
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream iss(line);
        if (!(iss >> maxVal)) {
            cerr << "Nu s-a putut citi max value" << endl;
            return false;
        }
        break;
    }

    //Citire pixel data
    image.resize(inaltime, vector<uint8_t>(latime));
    int pixel;
    for (int i = 0; i < inaltime; ++i) {
        for (int j = 0; j < latime; ++j) {
            if (!(file >> pixel)) {
                cerr << "Nu s-a putut citi pixel data" << endl;
                return false;
            }
            image[i][j] = static_cast<uint8_t>(pixel);
        }
    }

    file.close();
    return true;
}

bool writePGM(string& nume_fisier, vector<vector<uint8_t>>& image, int latime, int inaltime, int maxVal) {
    ofstream file(nume_fisier);
    if (!file.is_open()) {
        cerr << "Nu s-a putut crea fisierul " << nume_fisier << endl;
        return false;
    }

    file << "P2\n";
    //file << "# Created by median filter\n";
    file << latime << " " << inaltime << "\n";
    file << maxVal << "\n";

    for (int i = 0; i < inaltime; ++i) {
        for (int j = 0; j < latime; ++j) {
            file << static_cast<int>(image[i][j]);
            if (j == latime - 1) {
                file << "\n";
            } else {
                file << " ";
            }
        }
    }

    file.close();
    return true;
}

//Bordura
uint8_t getPixel(vector<vector<uint8_t>>& image, int x, int y, int latime, int inaltime) {
    int margineX = max(0, min(x, latime - 1));
    int margineY = max(0, min(y, inaltime - 1));
    return image[margineY][margineX];
}

void bubbleSort(vector<uint8_t>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void merge(vector<uint8_t>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<uint8_t> leftArr(n1), rightArr(n2);

    for (int i = 0; i < n1; ++i)
        leftArr[i] = arr[left + i];
    for (int j = 0; j < n2; ++j)
        rightArr[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k] = leftArr[i];
            i++;
        } else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}

// MergeSort implementation
void mergeSort(vector<uint8_t>& arr, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void mergeSort(vector<uint8_t>& arr) {
    if (arr.empty()) return;
    mergeSort(arr, 0, arr.size() - 1);
}

void applyMedianFilter(vector<vector<uint8_t>>& imgIntrare,
                      vector<vector<uint8_t>>& imgIesire,
                      int latime, int inaltime, int marimeFereastra,
                      const string& sortAlgorithm) {

    int k = marimeFereastra / 2;

    for (int y = 0; y < inaltime; ++y) {
        for (int x = 0; x < latime; ++x) {
            vector<uint8_t> window;

            for (int wy = -k; wy <= k; ++wy) {
                for (int wx = -k; wx <= k; ++wx) {
                    int pixelX = x + wx;
                    int pixelY = y + wy;
                    uint8_t pixel = getPixel(imgIntrare, pixelX, pixelY, latime, inaltime);
                    window.push_back(pixel);
                }
            }

            if (sortAlgorithm == "bubble") {
                bubbleSort(window);
            } else { // merge
                mergeSort(window);
            }

            imgIesire[y][x] = window[window.size() / 2];
        }
    }
}

int main() {
    string sortType, inputFile, outputFile;
    int marimeFereastra;

    cout << "Introduceti algoritm (bubble/merge), window size, fisier intrare, fisier iesire: ";
    cin >> sortType >> marimeFereastra >> inputFile >> outputFile;

    if (marimeFereastra % 2 == 0 || marimeFereastra < 1) {
        cerr << "Introduceti pozitiv/ nenul" << endl;
        return 1;
    }

    // Validate sort algorithm
    if (sortType != "bubble" && sortType != "merge") {
        cerr << "Alegeti algoritm corect" << endl;
        return 1;
    }

    // Read input image
    vector<vector<uint8_t>> imgIntrare;
    int latime, inaltime, maxVal;

    if (!readPGM(inputFile, imgIntrare, latime, inaltime, maxVal)) {
        cerr << "Nu s-a putut citi " << inputFile << endl;
        cerr << "Make sure test.pgm is in cmake-build-debug folder" << endl;
        return 1;
    }

//Output
    vector<vector<uint8_t>> imgIesire(inaltime, vector<uint8_t>(latime));

//filtru
    cout << "Aplicare cu " << sortType << " sort" << endl;
    applyMedianFilter(imgIntrare, imgIesire, latime, inaltime, marimeFereastra, sortType);

//scrie imagine
    if (!writePGM(outputFile, imgIesire, latime, inaltime, maxVal)) {
        return 1;
    }

    cout << "Succes! Outuput " << outputFile << endl;

    return 0;
}