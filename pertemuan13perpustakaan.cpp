#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// untuk struktur data buku
struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    int tersedia;
};

int main() {
    // inisial daftar buku awal sesuai skenario 
    vector<Buku> daftar_buku = {
        {"01", "Life After JustFriend", "Izzal Taufik Nursalam", "Gradien Mediatama", 1},
        {"02", "Mantappu Jiwa", "Jerome Polin", "GPU", 0},
        {"03", "3726 MDPL", "Nurwina Sari", "Romancious", 0},
        {"04", "Off the Record", "Ria SW", "GPU", 0}
    };

    string id_siswa = "104";
    vector<string> pinjaman_siswa = {"02", "04"}; // skenario awal
    string input_menu;

    cout << "Selamat datang di perpustakaan sekolah!\n";

    while (true) {
        // Tampilkan Menu
        cout << "\nPilihan menu:\n";
        cout << "1. Lihat tabel ('T')\n";
        cout << "2. Lihat pinjaman saya ('S')\n";
        cout << "3. Pinjam buku ('P')\n";
        cout << "4. Kembalikan buku ('K')\n";
        cout << "5. Keluar ('L')\n";
        cout << "Your input: _";
        cin >> input_menu;

        char pilihan = toupper(input_menu[0]);

        // menu 1. lihat tabel buku ('T')
        if (pilihan == 'T') {
            cout << "\nID | JUDUL | PENGARANG | PENERBIT | TERSEDIA\n";
            for (const auto& b : daftar_buku) {
                cout << b.id << " | " << b.judul << " | " << b.pengarang << " | " << b.penerbit << " | " << b.tersedia << "\n";
            }
        } 
        // menu 2. lihat pinjaman saya ('S')
        else if (pilihan == 'S') {
            cout << "\nNomor siswa " << id_siswa << " sedang meminjam buku ";
            for (size_t i = 0; i < pinjaman_siswa.size(); ++i) {
                cout << pinjaman_siswa[i] << (i + 1 < pinjaman_siswa.size() ? ", " : "");
            }
            cout << "\n";
        } 
        // menu 3. pinjam buku ('P')
        else if (pilihan == 'P') {
            if (pinjaman_siswa.size() >= 2) {
                cout << "\nAnda sudah meminjam 2 buku, tidak bisa meminjam lagi\n";
                continue;
            }

            string id_buku;
            cout << "Tulis ID buku yang akan dipinjam:\nYour input: _";
            cin >> id_buku;

            bool ditemukan = false;
            for (auto& b : daftar_buku) {
                if (b.id == id_buku) {
                    ditemukan = true;
                    if (b.tersedia == 0) {
                        cout << "Mohon maaf buku sedang dipinjam.\n";
                    } else {
                        b.tersedia = 0;
                        pinjaman_siswa.push_back(id_buku);
                        cout << "Siswa " << id_siswa << " telah berhasil meminjam buku " << id_buku << "\n";
                    }
                    break;
                }
            }
            if (!ditemukan) {
                cout << "Mohon maaf buku " << id_buku << " tidak ada di dalam daftar\n";
            }
        } 
        // menu 4. kembalikan buku ('K')
        else if (pilihan == 'K') {
            string id_buku;
            cout << "Tulis ID buku yang akan dikembalikan:\nYour input: _";
            cin >> id_buku;

            auto it = find(pinjaman_siswa.begin(), pinjaman_siswa.end(), id_buku);
            if (it != pinjaman_siswa.end()) {
                pinjaman_siswa.erase(it);
                for (auto& b : daftar_buku) {
                    if (b.id == id_buku) {
                        b.tersedia = 1;
                        break;
                    }
                }
                cout << "Siswa " << id_siswa << " telah berhasil mengembalikan buku " << id_buku << "\n";
            } else {
                bool ada_di_daftar = false;
                for (const auto& b : daftar_buku) {
                    if (b.id == id_buku) {
                        ada_di_daftar = true;
                        break;
                    }
                }
                if (ada_di_daftar) {
                    cout << "Buku " << id_buku << " tidak sedang Anda pinjam.\n";
                } else {
                    cout << "Mohon maaf buku " << id_buku << " tidak ada di dalam daftar.\n";
                }
            }
        } 
        // menu 5. jeluar ('L')
        else if (pilihan == 'L') {
            cout << "\nProgram ditutup\nTerima kasih\n";
            break;
        } 
        // input invalid
        else {
            cout << "\nInput tidak ada di pilihan menu\n";
        }
    }

    return 0;
}