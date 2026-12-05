# Nusantara Tour & Travel

## Nama Kelompok
**KCB Reborn**

## Anggota Kelompok

| No | Nama                     | NIM       |
|----|--------------------------|-----------|
| 1  | Kurnia Hafiz Arrasyid    | 251401008 |
| 2  | Geofrey Melvern          | 251401059 |
| 3  | Ferdinand Macalister     | 251401077 |
| 4  | Billiam Agsa Tatema Hia  | 251401110 |
| 5  | Dwaia Prananta Ginting   | 251401128 |

## Deskripsi Program

Nusantara Tour & Travel adalah aplikasi berbasis terminal (*terminal-based application*) yang dibuat dengan bahasa C++ untuk membantu agen perjalanan, wisatawan, dan admin dalam mencari paket wisata, mengatur rencana perjalanan (*itinerary*), menghitung biaya transportasi, dan merancang rute *shuttle* bus antardestinasi.

Program menyimpan 20 paket wisata (ID 201-220) dalam 4 kategori, yaitu Alam, Kuliner, Sejarah, dan Hiburan. Selain itu, program memodelkan 10 titik lokasi (titik 0 sampai 9) sebagai graf berbobot, dengan titik 0 sebagai Bandara / Terminal Pusat. Bobot tiap sisi adalah jarak dalam kilometer.

### Fitur

1. **Urutkan paket wisata (Sorting)**: mengurutkan paket berdasarkan harga tiket (termurah ke termahal atau sebaliknya), atau berdasarkan kategori lalu harga, menggunakan Merge Sort.
2. **Pencarian berdasarkan ID paket (Hash Table)**: menampilkan detail paket secara cepat hanya dengan memasukkan ID paket.
3. **Pencarian berdasarkan nama destinasi / harga (Searching)**: mencari paket berdasarkan nama destinasi atau kisaran harga dengan Linear Search / Binary Search.
4. **Keranjang booking dan riwayat pemesanan (Array & Hash)**: menambah dan menghapus paket dari itinerary, melakukan checkout, serta melihat detail riwayat pemesanan berdasarkan ID Booking.
5. **Simulasi rekomendasi urutan kunjungan (BFS & DFS)**: menampilkan urutan penelusuran seluruh titik wisata dari titik 0 dengan BFS (lokasi terdekat per tahap) dan DFS (eksplorasi rute mendalam).
6. **Rute terpendek dan biaya transportasi (Shortest Path)**: menghitung rute terpendek dari titik 0 ke titik wisata pilihan pengguna beserta estimasi biaya dengan tarif Rp 3.500/km.
7. **Perencanaan jalur shuttle bus (Minimum Spanning Tree)**: menentukan jalur shuttle minimum yang menghubungkan titik 0 sampai 9 dengan total jarak tempuh seminimal mungkin.

### Struktur Data dan Algoritma

| Materi                | Penerapan                                  |
|-----------------------|--------------------------------------------|
| Sorting               | Merge Sort pada data paket                 |
| Hash                  | Hash Table berdasarkan ID paket / booking  |
| Searching             | Linear Search / Binary Search              |
| Array & Hash          | Keranjang booking dan riwayat pemesanan    |
| Traversal Graf        | BFS dan DFS                                |
| Shortest Path         | Algoritma jalur terpendek pada graf        |
| Minimum Spanning Tree | Jalur shuttle bus minimum                  |

Graf disimpan sebagai *adjacency matrix* (`vector<vector<int>>`), dan seluruh data paket serta sisi graf sudah terisi otomatis saat program dijalankan.

## Video Presentasi

[Tonton di YouTube](LINK_YOUTUBE_DI_SINI) *Masih belum ada link*
