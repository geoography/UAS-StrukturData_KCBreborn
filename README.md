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

| Menu | Fitur | Penjelasan |
|------|-------|------------|
| 1 | Lihat semua paket | Menampilkan seluruh 20 paket wisata dalam bentuk tabel. |
| 2 | Urutkan paket (Sorting) | Mengurutkan berdasarkan harga (ascending/descending) atau kategori lalu harga, menggunakan Merge Sort. |
| 3 | Cari paket berdasarkan ID (Hash) | Menampilkan detail paket langsung dari ID, serta struktur Hash Table. |
| 4 | Cari paket berdasarkan nama / harga (Searching) | Linear Search untuk nama destinasi, Binary Search untuk kisaran harga. |
| 5 | Keranjang booking & riwayat pemesanan | Tambah/hapus paket, checkout, dan lihat riwayat berdasarkan ID Booking (format `BK001`, `BK002`, dst.). |
| 6 | Simulasi rekomendasi urutan kunjungan (BFS & DFS) | Urutan penelusuran titik wisata dari titik 0. |
| 7 | Rute terpendek & biaya transportasi | Dijkstra dari titik 0 ke titik tujuan, dengan tarif Rp 3.500/km. |
| 8 | Perencanaan jalur shuttle bus | Minimum Spanning Tree dengan algoritma Prim. |

### Struktur Data dan Algoritma

| Materi                | Penerapan                                                                 |
|-----------------------|---------------------------------------------------------------------------|
| Sorting               | Merge Sort pada data paket                                                |
| Hash                  | Hash Table (ukuran 13, `h(ID) = ID mod 13`, chaining) untuk ID paket; Hash Table terpisah untuk ID Booking |
| Searching             | Linear Search (nama destinasi), Binary Search (kisaran harga)             |
| Array & Hash          | Keranjang booking (array/vector) dan riwayat pemesanan (hash)             |
| Traversal Graf        | BFS (antrean, per tahap) dan DFS (rekursif)                               |
| Shortest Path         | Algoritma Dijkstra                                                        |
| Minimum Spanning Tree | Algoritma Prim                                                            |

Graf disimpan sebagai *adjacency matrix* (`vector<vector<int>>`), dan seluruh data paket serta sisi graf sudah terisi otomatis saat program dijalankan.

## Video Presentasi

[Tonton di YouTube](LINK_YOUTUBE_DI_SINI) *Masih belum ada link*
