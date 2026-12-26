# Music Streaming Playlist System

Program ini merupakan simulasi katalog musik dan pengelolaan playlist berbasis terminal. Antarmuka menggunakan kotak Unicode dan membagi fitur ke beberapa submenu agar daftar operasi tidak menumpuk pada satu layar.

## Menjalankan program

```bash
cmake -S . -B build
cmake --build build
./build/strukdat
```

Compiler harus mendukung C++17.

## Struktur data yang digunakan

| Bagian | Struktur data | Alasan penggunaan |
|---|---|---|
| Katalog lagu | Binary Search Tree (BST) | Lagu dicari dan dikelola berdasarkan ID. Tampilan katalog menggunakan traversal inorder agar ID tampil terurut. |
| Daftar genre | Singly Linked List (SLL) | Operasi tambah dan hapus genre dilakukan melalui simpul yang saling terhubung satu arah. |
| Daftar pengguna | Doubly Linked List (DLL) | Daftar memiliki penunjuk awal dan akhir serta tautan ke elemen sebelumnya dan berikutnya. |
| Playlist pengguna | BST | Setiap pengguna mempunyai pohon playlist sendiri, dengan ID lagu sebagai kunci. |
| Antrean pemutar | DLL | Antrean diproses dari depan ke belakang. DLL juga memudahkan pelepasan lagu yang dipilih dari tengah antrean. |
| Riwayat pemutaran | Stack berbasis SLL | Lagu terbaru berada di bagian teratas dan dapat diambil dengan operasi pop. |
| Antrean hasil penelusuran | Queue berbasis SLL | Hasil traversal diproses secara FIFO sehingga urutannya tetap mengikuti urutan sumber. |
| Riwayat exception | Stack berbasis SLL | Kesalahan terbaru disimpan di bagian teratas dan riwayat dapat ditampilkan, dicari, atau dibersihkan. |

## Fitur aplikasi

- **Katalog lagu:** menampilkan, mencari berdasarkan ID/judul/artis, menambah, menghapus, serta menghubungkan atau melepaskan genre.
- **Genre:** menampilkan, mencari berdasarkan ID/nama, menambah, dan menghapus. Genre yang masih terhubung dengan lagu katalog harus dilepaskan terlebih dahulu.
- **Pengguna:** menampilkan, mencari berdasarkan username/nama lengkap, menambah, dan menghapus.
- **Playlist:** menampilkan dan mencari lagu dalam playlist pengguna, serta menambah atau menghapus lagu.
- **Pemutar:** menampilkan dan mencari antrean, menambah atau menghapus lagu dalam antrean, memutar lagu berikutnya, menampilkan dan mencari riwayat, menghapus riwayat terbaru, membersihkan seluruh riwayat, serta menghitung durasi antrean.
- **Exception handler:** menampilkan, mencari, dan membersihkan riwayat kesalahan.

Pencarian teks tidak membedakan huruf besar dan kecil.

## Exception handler buatan sendiri

`ExceptionInfo` adalah tipe data exception milik program yang menyimpan sumber kesalahan dan pesan kesalahan. Fungsi ADT memanggil `ThrowException()` ketika menemukan kondisi yang tidak valid. Menu menangkap `ExceptionInfo`, kemudian `HandleException()` mencatatnya ke `ExceptionStack`.

`ExceptionStack` dibuat sendiri sebagai SLL dengan operasi inti push dan pop. Stack ini juga menjadi riwayat kesalahan yang dapat diakses dari menu **Riwayat kesalahan**. Sintaks `throw`, `try`, dan `catch` tetap merupakan mekanisme bahasa C++; yang dibuat sendiri adalah tipe data exception, format pesan, handler aplikasi, dan struktur penyimpanan riwayatnya.

## Utilitas konversi angka

`StringToInt()` membaca digit satu per satu, memeriksa karakter yang tidak valid, dan mendeteksi overflow. Dengan demikian program tidak bergantung pada `std::stoi()` dan tidak memerlukan parameter penunjuk posisi hasil parsing.
