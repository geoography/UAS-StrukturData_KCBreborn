#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <climits>
#include <iomanip>
#include <cstdint>
#include <cctype>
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

        void dfsUntil(int currentVertex, vector<bool>& visited){
            visited[currentVertex] = true;
            cout << currentVertex << " ";

            for (int i = 0; i < numberVertex; i++){
                if (jarak[currentVertex][i] != 0 && !visited[i]){
                    dfsUntil(i, visited);
                }
            }
        }

        int minKey(vector<int>& key, vector<bool>& mstSet){
            int minBobot = INT_MAX;
            int minIndex = -1;

            for (int v = 0; v < numberVertex; v++){
                if (!mstSet[v] && key[v] < minBobot){
                    minBobot = key[v];
                    minIndex = v;
                }
            }
            return minIndex;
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

        void bfs(int startVertex){
            if (startVertex < 0 || startVertex >= numberVertex){
                cout << "Titik awal tidak valid." << endl;
                return;
            }

            vector<bool> visited(numberVertex, false);
            queue<int> titikVisit;

            visited[startVertex] = true;
            titikVisit.push(startVertex);

            cout << "\n===== BFS (BREADTH-FIRST SEARCH) =====" << endl;
            cout << "Urutan kunjungan dari titik " << startVertex << ": ";

            while (!titikVisit.empty()){
                int currentVertex = titikVisit.front();
                titikVisit.pop();

                cout << currentVertex << " ";

                for (int i = 0; i < numberVertex; i++){
                    if (jarak[currentVertex][i] != 0 && !visited[i]){
                        visited[i] = true;
                        titikVisit.push(i);
                    }
                }
            }
            cout << endl;
        }

        void dfs(int startVertex){
            if (startVertex < 0 || startVertex >= numberVertex){
                cout << "Titik awal tidak valid." << endl;
                return;
            }

            vector<bool> visited(numberVertex, false);

            cout << "\n===== DFS (DEPTH-FIRST SEARCH) =====" << endl;
            cout << "Urutan kunjungan dari titik " << startVertex << ": ";
            dfsUntil(startVertex, visited);
            cout << endl;
        }

        void prim(){
            vector<int> parent(numberVertex, -1);
            vector<int> key(numberVertex, INT_MAX);
            vector<bool> mstSet(numberVertex, false);

            key[0] = 0;

            for (int count = 0; count < numberVertex; count++){
                int u = minKey(key, mstSet);

                if (u == -1){
                    cout << "Graf tidak terhubung!" << endl;
                    return;
                }

                mstSet[u] = true;

                for (int v = 0; v < numberVertex; v++){
                    if (jarak[u][v] != 0 && !mstSet[v] && jarak[u][v] < key[v]){
                        parent[v] = u;
                        key[v] = jarak[u][v];
                    }
                }
            }

            int totalBobot = 0;

            cout << "\n===== JALUR SHUTTLE BUS (MINIMUM SPANNING TREE) =====" << endl;
            cout << "Edge pada MST (Prim) :" << endl;

            for (int i = 1; i < numberVertex; i++){
                cout << parent[i] << " - " << i << " : " << jarak[i][parent[i]] << endl;
                totalBobot += jarak[i][parent[i]];
            }

            cout << "Total Bobot MST: " << totalBobot << " km" << endl;
        }

                void dijkstra(int tujuan){
            const long long TARIF_PER_KM = 3500;

            if (tujuan < 0 || tujuan >= numberVertex){
                cout << "Titik tujuan tidak valid." << endl;
                return;
            }

            vector<int> dist(numberVertex, INT_MAX);
            vector<int> parent(numberVertex, -1);
            vector<bool> visited(numberVertex, false);

            dist[0] = 0;

            for (int count = 0; count < numberVertex; count++){
                int u = minKey(dist, visited);
                if (u == -1) break;

                visited[u] = true;

                for (int v = 0; v < numberVertex; v++){
                    if (jarak[u][v] != 0 && !visited[v] && dist[u] + jarak[u][v] < dist[v]){
                        dist[v] = dist[u] + jarak[u][v];
                        parent[v] = u;
                    }
                }
            }

            if (dist[tujuan] == INT_MAX){
                cout << "Tidak ada rute menuju titik " << tujuan << "." << endl;
                return;
            }

            vector<int> rute;
            for (int v = tujuan; v != -1; v = parent[v]){
                rute.insert(rute.begin(), v);
            }

            cout << "\n===== RUTE TERPENDEK (DIJKSTRA) =====" << endl;
            cout << "Rute           : ";
            for (int i = 0; i < (int)rute.size(); i++){
                cout << rute[i];
                if (i < (int)rute.size() - 1) cout << " -> ";
            }
            cout << endl;
            cout << "Total jarak    : " << dist[tujuan] << " km" << endl;
            cout << "Estimasi biaya : Rp " << dist[tujuan] * TARIF_PER_KM << endl;
        }

        void tampilkanTerurut(bool perKategori, bool asc){
            vector<Node> dataUrut = dataPaket;   
            mergeSort(dataUrut, 0, (int)dataUrut.size() - 1, perKategori, asc);
            printTabel(dataUrut);
        }

         const vector<Node>& getDataPaket() const {
            return dataPaket;
        }

        vector<Node> getDataUrutHarga(){
            vector<Node> dataUrut = dataPaket;
            mergeSort(dataUrut, 0, (int)dataUrut.size() - 1, false, true);
            return dataUrut;
        }

        void cetakTabel(const vector<Node>& data){
            printTabel(data);
        }
};

class HashTable{
    private:
        static const int UKURAN = 13;          
        vector<Node> tabel[UKURAN];

        int hashFunction(int id) const {
            return id % UKURAN;
        }

    public:
        void insert(const Node& data){
            int idx = hashFunction(data.id);

            for (Node& n : tabel[idx]){
                if (n.id == data.id){
                    n = data;
                    return;
                }
            }
            tabel[idx].push_back(data);
        }

        const Node* search(int id) const {
            int idx = hashFunction(id);
            for (const Node& n : tabel[idx]){
                if (n.id == id) return &n;
            }
            return nullptr;
        }

        int getIndex(int id) const {
            return hashFunction(id);
        }

        void tampilkanStruktur() const {
            cout << "\nStruktur Hash Table (ukuran " << UKURAN
                 << ", h(ID) = ID mod " << UKURAN << ")" << endl;
            cout << setfill('-') << setw(50) << "" << setfill(' ') << endl;

            for (int i = 0; i < UKURAN; i++){
                cout << "[" << right << setw(2) << i << "] ";
                if (tabel[i].empty()){
                    cout << "kosong";
                } else {
                    for (int k = 0; k < (int)tabel[i].size(); k++){
                        cout << tabel[i][k].id;
                        if (k < (int)tabel[i].size() - 1) cout << " -> ";
                    }
                }
                cout << endl;
            }
        }
};

struct Booking{
    string idBooking;
    vector<Node> item;
    long long total;
};

class Keranjang{
    private:
        vector<Node> isi;

    public:
        bool kosong() const {
            return isi.empty();
        }

        int jumlahItem() const {
            return (int)isi.size();
        }

        bool tambah(const Node& n){
            for (const Node& e : isi){
                if (e.id == n.id) return false;
            }
            isi.push_back(n);
            return true;
        }

        bool hapus(int id){
            for (int i = 0; i < (int)isi.size(); i++){
                if (isi[i].id == id){
                    isi.erase(isi.begin() + i);
                    return true;
                }
            }
            return false;
        }

        long long totalHarga() const {
            long long t = 0;
            for (const Node& e : isi){
                t += e.harga;
            }
            return t;
        }

        vector<Node> ambilIsi() const {
            return isi;
        }

        void kosongkan(){
            isi.clear();
        }
};

class HashRiwayat{
    private:
        static const int UKURAN = 13;
        vector<Booking> tabel[UKURAN];
        int counter = 0;

        int hashFunction(const string& id) const {
            int jumlah = 0;
            for (char c : id){
                if (isdigit((unsigned char)c)) jumlah += c - '0';
            }
            return jumlah % UKURAN;
        }

    public:
        string checkout(const vector<Node>& item, long long total){
            counter++;
            string nomor = to_string(counter);
            while ((int)nomor.size() < 3){
                nomor = "0" + nomor;
            }

            Booking b;
            b.idBooking = "BK" + nomor;
            b.item = item;
            b.total = total;

            tabel[hashFunction(b.idBooking)].push_back(b);
            return b.idBooking;
        }

        const Booking* search(const string& id) const {
            int idx = hashFunction(id);
            for (const Booking& b : tabel[idx]){
                if (b.idBooking == id) return &b;
            }
            return nullptr;
        }
};

void tampilkanDetailPaket(const Node& n){
    cout << "\n===== DETAIL PAKET WISATA =====" << endl;
    cout << left << setw(12) << "ID"       << ": " << n.id       << endl;
    cout << left << setw(12) << "Nama"     << ": " << n.paket    << endl;
    cout << left << setw(12) << "Kategori" << ": " << n.kategori << endl;
    cout << left << setw(12) << "Harga"    << ": Rp " << n.harga << endl;
}

string keHurufKecil(string s){
    for (char& c : s){
        c = (char)tolower((unsigned char)c);
    }
    return s;
}

vector<Node> linearSearchNama(const vector<Node>& data, const string& kataKunci){
    vector<Node> hasil;
    string kunci = keHurufKecil(kataKunci);

    for (int i = 0; i < (int)data.size(); i++){
        if (keHurufKecil(data[i].paket).find(kunci) != string::npos){
            hasil.push_back(data[i]);
        }
    }
    return hasil;
}

int binarySearchBatasBawah(const vector<Node>& data, long long hargaMin){
    int kiri = 0;
    int kanan = (int)data.size() - 1;
    int hasil = (int)data.size();      

    while (kiri <= kanan){
        int tengah = kiri + (kanan - kiri) / 2;

        if (data[tengah].harga >= hargaMin){
            hasil = tengah;            
            kanan = tengah - 1;
        } else {
            kiri = tengah + 1;
        }
    }
    return hasil;
}

vector<Node> binarySearchKisaranHarga(const vector<Node>& dataUrut, long long hargaMin, long long hargaMax){
    vector<Node> hasil;
    int mulai = binarySearchBatasBawah(dataUrut, hargaMin);

    for (int i = mulai; i < (int)dataUrut.size() && dataUrut[i].harga <= hargaMax; i++){
        hasil.push_back(dataUrut[i]);
    }
    return hasil;
}

int main(){
    Graph graphh;
    int pilih = -1;

    HashTable hashPaket;
    for (const Node& n : graphh.getDataPaket()){
        hashPaket.insert(n);
    }

    Keranjang keranjang;
    HashRiwayat riwayat;

    while (pilih != 0){
        cout << "\n=== NUSANTARA TOUR & TRAVEL ===" << endl;
        cout << "1. Lihat semua paket" << endl;
        cout << "2. Urutkan paket (Sorting)" << endl;
        cout << "3. Cari paket berdasarkan ID (Hash)" << endl;
        cout << "4. Cari paket berdasarkan nama / harga (Searching)" << endl;
        cout << "5. Keranjang booking & riwayat pemesanan" << endl;
        cout << "6. Simulasi rekomendasi urutan kunjungan (BFS & DFS)" << endl;
        cout << "7. Rute terpendek & biaya transportasi (Shortest Path)" << endl;
        cout << "8. Perencanaan jalur shuttle bus (Minimum Spanning Tree)" << endl;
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
        else if (pilih == 3){
            int sub;
            cout << "\n1. Cari paket berdasarkan ID" << endl;
            cout << "2. Lihat struktur Hash Table" << endl;
            cout << "Pilih: ";
            cin >> sub;

            if (sub == 1){
                int idCari;
                cout << "Masukkan ID Paket (contoh: 205): ";
                cin >> idCari;

                const Node* hasil = hashPaket.search(idCari);
                if (hasil != nullptr){
                    cout << "Ditemukan di slot hash ke-" << hashPaket.getIndex(idCari) << endl;
                    tampilkanDetailPaket(*hasil);
                } else {
                    cout << "Paket dengan ID " << idCari << " tidak ditemukan." << endl;
                }
            }
            else if (sub == 2){
                hashPaket.tampilkanStruktur();
            }
            else {
                cout << "Pilihan tidak valid" << endl;
            }
        }
        else if (pilih == 4){
            int sub;
            cout << "\nCari berdasarkan:" << endl;
            cout << "1. Nama destinasi (Linear Search)" << endl;
            cout << "2. Kisaran harga (Binary Search)" << endl;
            cout << "Pilih: ";
            cin >> sub;

            if (sub == 1){
                string kataKunci;
                cout << "Masukkan nama destinasi (contoh: toba): ";
                cin.ignore(1000, '\n');            // buang sisa enter dari input sebelumnya
                getline(cin, kataKunci);

                vector<Node> hasil = linearSearchNama(graphh.getDataPaket(), kataKunci);
                if (!hasil.empty()){
                    cout << "\nDitemukan " << hasil.size() << " paket:" << endl;
                    graphh.cetakTabel(hasil);
                } else {
                    cout << "Paket dengan nama \"" << kataKunci << "\" tidak ditemukan." << endl;
                }
            }
            else if (sub == 2){
                long long hargaMin, hargaMax;
                cout << "Harga minimum (Rp): ";
                cin >> hargaMin;
                cout << "Harga maksimum (Rp): ";
                cin >> hargaMax;

                if (hargaMin > hargaMax){
                    cout << "Harga minimum tidak boleh lebih besar dari harga maksimum." << endl;
                } else {
                    vector<Node> dataUrut = graphh.getDataUrutHarga();   // wajib terurut
                    vector<Node> hasil = binarySearchKisaranHarga(dataUrut, hargaMin, hargaMax);

                    if (!hasil.empty()){
                        cout << "\nDitemukan " << hasil.size() << " paket dengan harga Rp "
                             << hargaMin << " - Rp " << hargaMax << ":" << endl;
                        graphh.cetakTabel(hasil);
                    } else {
                        cout << "Tidak ada paket dalam kisaran harga tersebut." << endl;
                    }
                }
            }
            else {
                cout << "Pilihan tidak valid" << endl;
            }
        }
        else if (pilih == 5){
            int sub;
            cout << "\n=== KERANJANG & PEMESANAN ===" << endl;
            cout << "1. Lihat keranjang" << endl;
            cout << "2. Tambah paket ke keranjang" << endl;
            cout << "3. Hapus paket dari keranjang" << endl;
            cout << "4. Checkout (konfirmasi pemesanan)" << endl;
            cout << "5. Lihat riwayat pemesanan (ID Booking)" << endl;
            cout << "Pilih: ";
            cin >> sub;

            if (sub == 1){
                if (keranjang.kosong()){
                    cout << "Keranjang masih kosong." << endl;
                } else {
                    graphh.cetakTabel(keranjang.ambilIsi());
                    cout << "Total: Rp " << keranjang.totalHarga() << endl;
                }
            }
            else if (sub == 2){
                int idTambah;
                cout << "Masukkan ID Paket (contoh: 205): ";
                cin >> idTambah;

                const Node* n = hashPaket.search(idTambah);
                if (n == nullptr){
                    cout << "Paket dengan ID " << idTambah << " tidak ditemukan." << endl;
                } else if (keranjang.tambah(*n)){
                    tampilkanDetailPaket(*n);
                    cout << "Ditambahkan ke keranjang." << endl;
                } else {
                    cout << "Paket sudah ada di keranjang." << endl;
                }
            }
            else if (sub == 3){
                if (keranjang.kosong()){
                    cout << "Keranjang masih kosong." << endl;
                } else {
                    graphh.cetakTabel(keranjang.ambilIsi());
                    int idHapus;
                    cout << "Masukkan ID Paket yang ingin dihapus: ";
                    cin >> idHapus;

                    if (keranjang.hapus(idHapus)){
                        cout << "Paket ID " << idHapus << " dihapus dari keranjang." << endl;
                    } else {
                        cout << "Paket ID " << idHapus << " tidak ada di keranjang." << endl;
                    }
                }
            }
            else if (sub == 4){
                if (keranjang.kosong()){
                    cout << "Keranjang masih kosong, tidak bisa checkout." << endl;
                } else {
                    string idBooking = riwayat.checkout(keranjang.ambilIsi(), keranjang.totalHarga());
                    cout << "\n===== PEMESANAN BERHASIL =====" << endl;
                    cout << "ID Booking : " << idBooking << endl;
                    graphh.cetakTabel(keranjang.ambilIsi());
                    cout << "Total      : Rp " << keranjang.totalHarga() << endl;
                    keranjang.kosongkan();
                }
            }
            else if (sub == 5){
                string idCari;
                cout << "Masukkan ID Booking (contoh: BK001): ";
                cin >> idCari;

                const Booking* b = riwayat.search(idCari);
                if (b == nullptr){
                    cout << "Booking dengan ID " << idCari << " tidak ditemukan." << endl;
                } else {
                    cout << "\n===== DETAIL RIWAYAT PEMESANAN =====" << endl;
                    cout << "ID Booking : " << b->idBooking << endl;
                    graphh.cetakTabel(b->item);
                    cout << "Total      : Rp " << b->total << endl;
                }
            }
            else {
                cout << "Pilihan tidak valid" << endl;
            }
        }
        else if (pilih == 6){
            int sub;
            cout << "\n=== SIMULASI REKOMENDASI URUTAN KUNJUNGAN ===" << endl;
            cout << "1. BFS - lokasi terdekat per tahap" << endl;
            cout << "2. DFS - eksplorasi rute mendalam" << endl;
            cout << "3. Tampilkan keduanya" << endl;
            cout << "Pilih: ";
            cin >> sub;

            if (sub == 1 || sub == 3){
                graphh.bfs(0);
            }
            if (sub == 2 || sub == 3){
                graphh.dfs(0);
            }
            if (sub < 1 || sub > 3){
                cout << "Pilihan tidak valid" << endl;
            }
        }
        else if (pilih == 7){
            int tujuan;
            cout << "\nTitik awal: 0 (Bandara / Terminal Pusat)" << endl;
            cout << "Masukkan titik wisata tujuan (1-9): ";
            cin >> tujuan;

            graphh.dijkstra(tujuan);
        }
        else if (pilih == 8){
            graphh.prim();
        }

        else if (pilih != 0){
            cout << "Pilihan tidak valid" << endl;
        }
    }

    return 0;
}
