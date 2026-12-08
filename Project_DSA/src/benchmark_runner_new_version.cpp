#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <fstream>
using namespace std;
using namespace std::chrono;

bool isSatisfyPlain(int row, int col, int n, 
                    const vector<bool>& cols, 
                    const vector<bool>& diag1, 
                    const vector<bool>& diag2) {
    int d1 = row - col + n - 1;
    int d2 = row + col;
    return (!cols[col] && !diag1[d1] && !diag2[d2]);
}

void solvePlain(int row, int n, vector<bool>& cols, vector<bool>& diag1, vector<bool>& diag2, 
                vector<int>& board, long long& solutions, long long& nodes) {
    nodes++;
    if (row == n) {
        solutions++;
        return;
    }
    for (int col = 0; col < n; col++) {
        if (isSatisfyPlain(row, col, n, cols, diag1, diag2)) {
            int d1 = row - col + n - 1;
            int d2 = row + col;
            board[row] = col;
            cols[col] = diag1[d1] = diag2[d2] = true;
            solvePlain(row + 1, n, cols, diag1, diag2, board, solutions, nodes);
            cols[col] = diag1[d1] = diag2[d2] = false;
        }
    }
}

bool isSatisfyBitmask(int bit, int colmask, int ld, int rd) {
    return ((colmask | ld | rd) & bit) == 0;
}

void solveBitmask(int row, int ld, int rd, int colmask, int n, 
                  long long& solutions, long long& nodes) {
    nodes++;
    int all_ones = (1 << n) - 1;
    if (colmask == all_ones) {
        solutions++;
        return;
    }
    int available = ~(colmask | ld | rd) & all_ones;
    while (available) {
        int bit = available & -available;
        available -= bit;
        if (isSatisfyBitmask(bit, colmask, ld, rd)) {
            solveBitmask(row + 1, (ld | bit) << 1, (rd | bit) >> 1, colmask | bit, n, solutions, nodes);
        }
    }
}

struct BenchmarkItem {
    int n;
    long long solutions;
    long long nodesPlain;
    long long nodesBitmask;
    double timePlain;
    double timeBitmask;
    double speedup;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=========================================================================\n";
    cout << "   RUNNER DO BENCHMARK TOAN DIEN CAC MOC N (TUAN 4 - TONG KET)           \n";
    cout << "=========================================================================\n";

    vector<int> test_sizes;
    for (int n = 1; n <= 14; n++) {
    test_sizes.push_back(n);
    }
    vector<BenchmarkItem> tableData;

    for (int n : test_sizes) {
        cout << "Dang chay N = " << setw(2) << n << " ... " << flush;

        int repetitions = (n <= 4) ? 100000 : 1;

        long long s_plain = 0, nd_plain = 0;
        vector<bool> cols(n, false), diag1(2 * n, false), diag2(2 * n, false);
        vector<int> board(n, 0);

        auto t1 = high_resolution_clock::now();
        for (int r = 0; r < repetitions; r++) {
            s_plain = 0; 
            nd_plain = 0;
            fill(cols.begin(), cols.end(), false);
            fill(diag1.begin(), diag1.end(), false);
            fill(diag2.begin(), diag2.end(), false);
            solvePlain(0, n, cols, diag1, diag2, board, s_plain, nd_plain);
        }
        auto t2 = high_resolution_clock::now();
        double time_plain = duration<double>(t2 - t1).count() / repetitions;

        long long s_bit = 0, nd_bit = 0;
        auto t3 = high_resolution_clock::now();
        for (int r = 0; r < repetitions; r++) {
            s_bit = 0; 
            nd_bit = 0;
            solveBitmask(0, 0, 0, 0, n, s_bit, nd_bit);
        }
        auto t4 = high_resolution_clock::now();
        double time_bitmask = duration<double>(t4 - t3).count() / repetitions;

        double speedup = (time_bitmask > 1e-9) ? (time_plain / time_bitmask) : 1.0;

        tableData.push_back({
    n,
    s_bit,
    nd_plain,
    nd_bit,
    time_plain,
    time_bitmask,
    speedup
});
        cout << "Xong!\n"
             << "  -> Plain  : " << fixed << setprecision(8) << time_plain << " s\n"
             << "  -> Bitmask: " << fixed << setprecision(8) << time_bitmask << " s\n"
             << "  -> Speedup: " << fixed << setprecision(2) << speedup << "x nhanh hon\n";
    }

    ofstream outFile("../results/benchmark_final.csv");

if (!outFile.is_open()) {
    cerr << "Cannot create CSV file!";
    return 1;
}

outFile << "N,solutions,nodes_plain,nodes_bitmask,"
        << "time_plain,time_bitmask,speedup\n";

for (const auto& row : tableData) {
    outFile << row.n << ","
            << row.solutions << ","
            << row.nodesPlain << ","
            << row.nodesBitmask << ","
            << fixed << setprecision(10)
            << row.timePlain << ","
            << row.timeBitmask << ","
            << row.speedup << "\n";
}

outFile.close();

cout << "CSV exported successfully!";
}
