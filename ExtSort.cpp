#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>

using namespace std;

// Giới hạn bộ nhớ với một giá trị đặt sẵn
const int CHUNK_SIZE = 5; 

// Cấu trúc Min-Heap
struct HeapNode {
    double value;
    int fileIndex;
    
    // overwrite toán tử ">" để dùng Min-Heap
    bool operator>(const HeapNode& other) const {
        return value > other.value;
    }
};

// Hàm tạo file test
void createTestData(const string& filename, int totalNumbers) {
    ofstream out(filename, ios::binary);
    if (!out) {
        cout << "Loi tao file test!\n"; return;
    }
    cout << "--- Dang tao file test " << filename << " voi " << totalNumbers << " so thuc ---\n";
    for (int i = 0; i < totalNumbers; i++) {
        // tạo số thực ngẫu nhiên theo đề bài (range 0 --> 100)
        double val = (rand() % 10000) / 100.0; 
        out.write(reinterpret_cast<const char*>(&val), sizeof(double));
        cout << val << " ";
    }
    cout << "\n\n";
    out.close();
}

// ExtSort
void externalMergeSort(const string& inputFilename, const string& outputFilename) {
    ifstream inFile(inputFilename, ios::binary);
    if (!inFile) {
        cout << "Khong the mo file nguon!\n"; return;
    }

    cout << "========== BAT DAU PHA 1: CHIA NHO VA SAP XEP ==========\n";
    int chunkCount = 0;
    vector<string> tempFiles;
    vector<double> buffer;
    double tempVal;

    // Đọc từng phần, sắp xếp và ghi ra file tạm
    while (inFile.read(reinterpret_cast<char*>(&tempVal), sizeof(double))) {
        buffer.push_back(tempVal);
        
        if (buffer.size() == CHUNK_SIZE || inFile.peek() == EOF) {
            sort(buffer.begin(), buffer.end());
            
            string tempName = "temp_" + to_string(chunkCount) + ".bin";
            tempFiles.push_back(tempName);
            
            ofstream tempOut(tempName, ios::binary);
            cout << "Tao file tam [" << tempName << "] voi du lieu da sap xep: ";
            for (double v : buffer) {
                cout << v << " ";
                tempOut.write(reinterpret_cast<const char*>(&v), sizeof(double));
            }
            cout << "\n";
            tempOut.close();
            
            buffer.clear();
            chunkCount++;
        }
    }
    inFile.close();

    cout << "\n========== BAT DAU PHA 2: TRON CAC FILE TAM ==========\n";
    ofstream outFile(outputFilename, ios::binary);
    vector<ifstream> tempStreams(chunkCount);
    priority_queue<HeapNode, vector<HeapNode>, greater<HeapNode>> minHeap;

    // Mở tất cả file tạm và nạp phần tử đầu tiên của mỗi file vào Min-Heap
    for (int i = 0; i < chunkCount; i++) {
        tempStreams[i].open(tempFiles[i], ios::binary);
        double val;
        if (tempStreams[i].read(reinterpret_cast<char*>(&val), sizeof(double))) {
            minHeap.push({val, i});
        }
    }

    // Trộn dữ liệu
    cout << "Qua trinh ghi vao file ket qua: \n";
    while (!minHeap.empty()) {
        HeapNode root = minHeap.top();
        minHeap.pop();

        // Ghi phần tử nhỏ nhất ra output
        outFile.write(reinterpret_cast<const char*>(&root.value), sizeof(double));
        cout << root.value << " "; // Minh họa quá trình sắp xếp

        // Đọc phần tử tiếp theo từ file tạm vừa bị lấy mất dữ liệu
        double nextVal;
        if (tempStreams[root.fileIndex].read(reinterpret_cast<char*>(&nextVal), sizeof(double))) {
            minHeap.push({nextVal, root.fileIndex});
        }
    }
    cout << "\n\n========== HOAN THANH ==========\n";
}

int main() {
    string sourceFile, outputFile;
    int choice;
    cout << "1. Tao file du lieu mau (test.bin)\n";
    cout << "2. Chon file de sap xep\n";
    cout << "Nhap lua chon: ";
    cin >> choice;
    if (choice == 1) {
        createTestData("test.bin", 12); //Thay filepath trong string để tạo file bin ở destination mong muốn
        cout << "Da tao xong file mau. Hay chay lai chuong trinh va chon muc 2.\n";
    } else if (choice == 2) {
        cout << "Nhap ten file nguon (vd: test.bin hoặc filepath kèm bin filename): ";
        cin >> sourceFile;
        cout << "Nhap ten file ket qua mong muon (vd: result.bin hoặc filepath kèm bin filename): ";
        cin >> outputFile;
        
        externalMergeSort(sourceFile, outputFile);
    }
    return 0;
}