#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdint>
using namespace std;

struct Node{
    uint16_t id;
    string paket;
    string kategori;
    long long harga;
};

struct Edge{
    int u, v, w;
};

class Graph{
    private:
        int numberVertex;
        vector<vector<int>> jarak;
        vector<Node> dataPaket;

        void addEdge(int i, int j, int weight){
            if (i >= 0 && i < numberVertex && j >= 0 && j < numberVertex){
                jarak[i][j] = weight;
                jarak[j][i] = weight;
            } else {
                cout << "Index nonvalid" << endl;
            }
        }

        bool harusSebelum(const Node& a, const Node& b, bool perKategori, bool asc){
            if (perKategori && a.kategori != b.kategori){
                return a.kategori < b.kategori;
            }
            if (asc) return a.harga < b.harga;
            return a.harga > b.harga;
        }

        void merge(vector<Node>& data, int left, int mid, int right, bool perKategori, bool asc){
            vector<Node> temp;
            int i = left;
            int j = mid + 1;

            while (i <= mid && j <= right){
                if (!harusSebelum(data[j], data[i], perKategori, asc)){
                    temp.push_back(data[i]);
                    i++;
                } else {
                    temp.push_back(data[j]);
                    j++;
                }
            }

            while (i <= mid){
                temp.push_back(data[i]);
                i++;
            }

            while (j <= right){
                temp.push_back(data[j]);
                j++;
            }

            for (int k = 0; k < (int)temp.size(); k++){
                data[left + k] = temp[k];
            }
        }

        void mergeSort(vector<Node>& data, int left, int right, bool perKategori, bool asc){
            if (left >= right) return;

            int mid = left + (right - left) / 2;

            mergeSort(data, left, mid, perKategori, asc);
            mergeSort(data, mid + 1, right, perKategori, asc);

            merge(data, left, mid, right, perKategori, asc);
        }

        void printTabel(const vector<Node>& data){
            cout << left << setw(5)  << "ID"        << " | "
                 << setw(37) << "Nama Paket Wisata" << " | "
                 << setw(10) << "Kategori"          << " | "
                 << "Harga Tiket (Rp)" << endl;

            cout << setfill('-') << setw(80) << "" << setfill(' ') << endl;

            for (const Node& e : data){
                cout << left << setw(5)  << e.id    << " | "
                     << setw(37) << e.paket         << " | "
                     << setw(10) << e.kategori      << " | "
                     << "Rp " << right << setw(10) << e.harga << endl;
            }
        }

    public:
        Graph(int banyakTitik = 10){
            numberVertex = banyakTitik;
            jarak.assign(numberVertex, vector<int>(numberVertex, 0));

            dataPaket = {
                {201, "Trekking Air Terjun Sipiso-piso",     "Alam",    150000},
                {202, "Camping Bukit Holbung",               "Alam",    200000},
                {203, "Snorkeling Pulau Weh",                "Alam",    350000},
                {204, "Sunrise Gunung Sibayak",              "Alam",    175000},
                {205, "Wisata Danau Toba & Samosir",         "Alam",    250000},
                {206, "Tur Kuliner Malam Merdeka Walk",      "Kuliner", 120000},
                {207, "Wisata Kopi Tradisional Sidikalang",  "Kuliner",  95000},
                {208, "Food Tour Durian & Seafood",          "Kuliner", 180000},
                {209, "Kelas Masak Masakan Tradisional",     "Kuliner", 220000},
                {210, "Jajanan Pasar Lama Heritage",         "Kuliner",  85000},
                {211, "Tur Istana Maimun & Masjid Raya",     "Sejarah",  75000},
                {212, "Kunjungan Museum Negeri",             "Sejarah",  50000},
                {213, "Wisata Rumah Tjong A Fie",            "Sejarah",  65000},
                {214, "Napak Tilas Desa Adat Huta Siallagan","Sejarah", 110000},
                {215, "Eksplorasi Benteng & Gedung Tua",     "Sejarah",  90000},
                {216, "Tiket Terusan Mikie Funland",         "Hiburan", 135000},
                {217, "Wahana Air Waterpark",                "Hiburan", 100000},
                {218, "Konser Musik & Festival Budaya",      "Hiburan", 275000},
                {219, "Taman Hiburan Malam & Bianglala",     "Hiburan",  80000},
                {220, "Wahana Outbound & Flying Fox",        "Hiburan", 160000}
            };

            vector<Edge> daftarEdge = {
                {0, 1, 5}, {0, 2, 3}, {0, 4, 7}, {1, 3, 4}, {1, 5, 6},
                {2, 4, 2}, {2, 6, 9}, {3, 5, 3}, {3, 7, 8}, {4, 6, 5},
                {4, 8, 6}, {5, 7, 4}, {5, 9, 7}, {6, 8, 3}, {7, 9, 2}, {8, 9, 5}
            };

            for (const Edge& e : daftarEdge){
                addEdge(e.u, e.v, e.w);
            }
        }

        void printJarakMatrix(){
            for (int i = 0; i < numberVertex; i++){
                for (int j = 0; j < numberVertex; j++){
                    cout << jarak[i][j] << " ";
                }
                cout << endl;
            }
        }

        void printDataPaket(){
            printTabel(dataPaket);
        }

        void tampilkanTerurut(bool perKategori, bool asc){
            vector<Node> dataUrut = dataPaket;   
            mergeSort(dataUrut, 0, (int)dataUrut.size() - 1, perKategori, asc);
            printTabel(dataUrut);
        }
};

int main(){
    Graph graphh;
    int pilih = -1;

    while (pilih != 0){
        cout << "\n=== NUSANTARA TOUR & TRAVEL ===" << endl;
        cout << "1. Lihat semua paket" << endl;
        cout << "2. Urutkan paket (Sorting)" << endl;
        // tambahin fitur kalian di sini
        cout << "0. Keluar" << endl;
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1){
            graphh.printDataPaket();
        }
        else if (pilih == 2){
            int mode, arah;

            cout << "\nUrutkan berdasarkan:" << endl;
            cout << "1. Harga saja" << endl;
            cout << "2. Kategori, lalu harga" << endl;
            cout << "Pilih: ";
            cin >> mode;

            cout << "\nUrutan harga:" << endl;
            cout << "1. Ascending" << endl;
            cout << "2. Descending" << endl;
            cout << "Pilih: ";
            cin >> arah;

            if ((mode == 1 || mode == 2) && (arah == 1 || arah == 2)){
                cout << endl;
                graphh.tampilkanTerurut(mode == 2, arah == 1);
            } else {
                cout << "Pilihan tidak valid" << endl;
            }
        }
        else if (pilih != 0){
            cout << "Pilihan tidak valid" << endl;
        }
    }

    return 0;
}