#include <iostream> // Sertakan pustaka untuk operasi input/output
#include <fstream> // Sertakan pustaka untuk operasi input/output file
#include <string> // Sertakan pustaka untuk penanganan string
#include <ctime> // Sertakan pustaka untuk fungsi waktu
#include <cstdlib> // Sertakan pustaka untuk pembangkitan angka acak
#include "safe_stoi.h" // Sertakan header khusus untuk konversi string ke integer yang aman

using namespace std; // Gunakan namespace standar untuk menghindari prefiks std::

/* ============================================================
   SISTEM INFORMASI PERPUSTAKAAN
   ============================================================ */

struct Buku { // Definisi struct untuk data buku
    string id_buku, isbn, judul, pengarang, penerbit, tahun; // tipe string untuk pengenal dan detail buku
    int stok; // tipe int untuk jumlah stok
};

struct Anggota { // Definisi struct untuk data anggota
    string id_anggota, nama, password, ttl; // tipe string untuk pengenal dan info pribadi anggota
    int disetujui; // tipe int untuk status persetujuan
};

struct Petugas { // Definisi struct untuk data petugas
    string id_petugas, nama, password, ttl; // tipe string untuk pengenal dan info pribadi petugas
};

struct Peminjaman { // Definisi struct untuk data peminjaman
    string id_peminjaman, id_anggota, id_buku; // tipe string untuk ID peminjaman dan terkait
    string tanggal_pinjam, batas_waktu, tanggal_kembali; // tipe string untuk tanggal
    int status; // tipe int untuk status peminjaman
    long denda; // tipe long untuk jumlah denda
    long payment_request; // tipe long untuk jumlah permintaan pembayaran
};

// =====================================================
// STORAGE
// =====================================================
Buku buku[200]; // array tipe Buku untuk menyimpan data buku
Anggota anggota[200]; // array tipe Anggota untuk menyimpan data anggota
Petugas petugas[200]; // array tipe Petugas untuk menyimpan data petugas
Peminjaman peminjaman[400]; // array tipe Peminjaman untuk menyimpan data peminjaman

int jumlahBuku=0, jumlahAnggota=0, jumlahPetugas=0, jumlahPinjam=0; // tipe int penghitung jumlah buku, anggota, petugas, dan peminjaman

// =====================================================
// RANDOM GENERATOR
// =====================================================
long stateRand() { // fungsi untuk menghasilkan state acak awal berdasarkan jumlah data saat ini
    long x = time(NULL); // ambil waktu saat ini sebagai seed dasar
    x ^= jumlahAnggota * 7919; // XOR dengan jumlah anggota dikali bilangan prima
    x ^= jumlahPetugas * 1237; // XOR dengan jumlah petugas dikali bilangan prima
    x ^= jumlahBuku * 4561; // XOR dengan jumlah buku dikali bilangan prima
    x ^= jumlahPinjam * 7411; // XOR dengan jumlah peminjaman dikali bilangan prima
    return x; // kembalikan state yang dihitung
}

long nextRandom(long &s) { // fungsi untuk menghasilkan angka acak berikutnya menggunakan linear congruential generator
    s = (s * 1103515245 + 12345) & 0x7fffffff; // update state dengan rumus LCG
    return s; // kembalikan state baru sebagai angka acak
}

string genNum(int digit, long &s) { // fungsi untuk menghasilkan string digit acak
    string out=""; // inisialisasi string kosong untuk output
    for(int i=0;i<digit;i++) { // loop untuk setiap digit
        int d = nextRandom(s) % 10; // dapatkan digit acak 0-9
        out += char('0'+d); // tambahkan digit sebagai karakter ke string
    }
    return out; // kembalikan string angka yang dihasilkan
}

string genIDAnggota() { // fungsi untuk menghasilkan ID anggota unik
    long s = stateRand(); // dapatkan state acak awal
    while(true){ // loop sampai ID unik ditemukan
        string id = genNum(9,s); // hasilkan string angka 9 digit
        bool ada=false; // flag untuk ID yang ada
        for(int i=0;i<jumlahAnggota;i++) // periksa terhadap semua anggota yang ada
            if(anggota[i].id_anggota==id) ada=true; // set flag jika ID ada
        if(!ada) return id; // kembalikan ID jika unik
    }
}

string genIDPetugas() { // fungsi untuk menghasilkan ID petugas unik
    long s = stateRand(); // dapatkan state acak awal
    while(true){ // loop sampai ID unik ditemukan
        string id = genNum(9,s); // hasilkan string angka 9 digit
        bool ada=false; // flag untuk ID yang ada
        for(int i=0;i<jumlahPetugas;i++) // periksa terhadap semua petugas yang ada
            if(petugas[i].id_petugas==id) ada=true; // set flag jika ID ada
        if(!ada) return id; // kembalikan ID jika unik
    }
}

string genIDBuku() { // fungsi untuk menghasilkan ID buku unik
    long s = stateRand(); // dapatkan state acak awal
    while(true){ // loop sampai ID unik ditemukan
        string id = genNum(6,s); // hasilkan string angka 6 digit
        bool ada=false; // flag untuk ID yang ada
        for(int i=0;i<jumlahBuku;i++) // periksa terhadap semua buku yang ada
            if(buku[i].id_buku==id) ada=true; // set flag jika ID ada
        if(!ada) return id; // kembalikan ID jika unik
    }
}

string genIDPeminjaman() { // fungsi untuk menghasilkan ID peminjaman unik
    long s = stateRand(); // dapatkan state acak awal
    while(true){ // loop sampai ID unik ditemukan
        string id = genNum(6,s); // hasilkan string angka 6 digit
        bool ada=false; // flag untuk ID yang ada
        for(int i=0;i<jumlahPinjam;i++) // periksa terhadap semua peminjaman yang ada
            if(peminjaman[i].id_peminjaman==id) ada=true; // set flag jika ID ada
        if(!ada) return id; // kembalikan ID jika unik
    }
}

// =====================================================
// TRIM
// =====================================================
string trim(const string &x){ // fungsi untuk menghapus spasi awal dan akhir dari string
    int a=0, b=x.size()-1; // inisialisasi indeks awal dan akhir
    while(a<x.size() && isspace(x[a])) a++; // pindahkan awal melewati spasi awal
    while(b>=0 && isspace(x[b])) b--; // pindahkan akhir sebelum spasi akhir
    if(b<a) return ""; // jika tidak ada karakter valid, kembalikan string kosong
    return x.substr(a,b-a+1); // kembalikan substring dari awal ke akhir
}

// =====================================================
// LEAP YEAR
// =====================================================
bool isLeap(int y) { // fungsi untuk memeriksa apakah tahun adalah tahun kabisat (disederhanakan, mengasumsikan kalender Gregorian)
    return y % 4 == 0; // kembalikan true jika tahun habis dibagi 4
}

// =====================================================
// DATE
// =====================================================
bool isDigits(const string &s){ // fungsi untuk memeriksa apakah string terdiri hanya dari digit
    if(s=="") return false; // string kosong bukan digit
    for(char c:s) // iterasi melalui setiap karakter
        if(!isdigit(c)) return false; // jika ada non-digit, kembalikan false
    return true; // semua karakter adalah digit
}

bool validDate(const string &d){ // fungsi untuk memvalidasi format tanggal YYYY-MM-DD dan memeriksa validitas
    if(d.size()!=10 || d[4]!='-' || d[7]!='-') return false; // periksa panjang dan pemisah
    string yy=d.substr(0,4), mm=d.substr(5,2), dd=d.substr(8,2); // ekstrak tahun, bulan, hari
    if(!isDigits(yy) || !isDigits(mm) || !isDigits(dd)) return false; // periksa apakah semua bagian adalah digit

    int y=safe_stoi(yy), m=safe_stoi(mm), da=safe_stoi(dd); // konversi ke integer
    if(m<1||m>12 || da<1) return false; // periksa rentang bulan dan hari

    int max=31; // maksimal hari default
    if(m==4||m==6||m==9||m==11) max=30; // sesuaikan untuk bulan 30 hari
    if(m==2) max = isLeap(y) ? 29 : 28; // sesuaikan untuk Februari

    return da<=max; // periksa apakah hari dalam rentang valid
}

string readDate(const string &msg){ // fungsi untuk membaca dan memvalidasi tanggal dari input pengguna
    string x; // variabel untuk menampung input
    while(true){ // loop sampai tanggal valid
        cout << msg; // tampilkan pesan prompt
        getline(cin,x); // baca baris input
        x=trim(x); // trim spasi
        if(validDate(x)) return x; // jika valid, kembalikan
        cout<<"Tanggal tidak valid.\n"; // pesan error
    }
}

string today(){ // fungsi untuk mendapatkan tanggal hari ini sebagai string YYYY-MM-DD
    time_t t=time(NULL); // dapatkan waktu saat ini
    tm*z=localtime(&t); // konversi ke struktur waktu lokal
    char buf[20]; // buffer untuk string yang diformat
    sprintf(buf,"%04d-%02d-%02d",z->tm_year+1900,z->tm_mon+1,z->tm_mday); // format tanggal
    return buf; // kembalikan string tanggal yang diformat
}

// =====================================================
// FIND
// =====================================================
int findAnggota(string id){ // fungsi untuk menemukan indeks anggota berdasarkan ID
    for(int i=0;i<jumlahAnggota;i++) // loop melalui semua anggota
        if(anggota[i].id_anggota==id) return i; // kembalikan indeks jika ID cocok
    return -1; // kembalikan -1 jika tidak ditemukan
}

int findPetugas(string id){ // fungsi untuk menemukan indeks petugas berdasarkan ID
    for(int i=0;i<jumlahPetugas;i++) // loop melalui semua petugas
        if(petugas[i].id_petugas==id) return i; // kembalikan indeks jika ID cocok
    return -1; // kembalikan -1 jika tidak ditemukan
}

int findBuku(string id){ // fungsi untuk menemukan indeks buku berdasarkan ID
    for(int i=0;i<jumlahBuku;i++) // loop melalui semua buku
        if(buku[i].id_buku==id) return i; // kembalikan indeks jika ID cocok
    return -1; // kembalikan -1 jika tidak ditemukan
}

int findPeminjaman(string id){ // fungsi untuk menemukan indeks peminjaman berdasarkan ID
    for(int i=0;i<jumlahPinjam;i++) // loop melalui semua peminjaman
        if(peminjaman[i].id_peminjaman==id) return i; // kembalikan indeks jika ID cocok
    return -1; // kembalikan -1 jika tidak ditemukan
}

// =====================================================
// APPEND
// =====================================================
void appendBuku(const Buku &b){ // fungsi untuk menambahkan data buku ke file
    ofstream f("buku.txt",ios::app); // buka file dalam mode append
    f<<"+--------------------------------+\n"; // tulis baris header
    f<<"|              BUKU              |\n"; // tulis judul bagian buku
    f<<"+--------------------------------+\n"; // tulis baris pemisah
    f<<"| id_buku : "<<b.id_buku<<"\n"; // tulis ID buku
    f<<"| isbn : "<<b.isbn<<"\n"; // tulis ISBN
    f<<"| judul : "<<b.judul<<"\n"; // tulis judul
    f<<"| pengarang : "<<b.pengarang<<"\n"; // tulis pengarang
    f<<"| penerbit : "<<b.penerbit<<"\n"; // tulis penerbit
    f<<"| tahun : "<<b.tahun<<"\n"; // tulis tahun
    f<<"| stok : "<<b.stok<<"\n"; // tulis stok
    f<<"+--------------------------------+\n\n"; // tulis footer dan baris kosong
}

void appendAnggota(const Anggota &a){ // fungsi untuk menambahkan data anggota ke file
    ofstream f("anggota.txt",ios::app); // buka file dalam mode append
    f<<"+--------------------------------+\n"; // tulis baris header
    f<<"|            ANGGOTA             |\n"; // tulis judul bagian anggota
    f<<"+--------------------------------+\n"; // tulis baris pemisah
    f<<"| id_anggota : "<<a.id_anggota<<"\n"; // tulis ID anggota
    f<<"| nama : "<<a.nama<<"\n"; // tulis nama
    f<<"| password : "<<a.password<<"\n"; // tulis password
    f<<"| ttl : "<<a.ttl<<"\n"; // tulis tanggal lahir
    f<<"| disetujui : "<<a.disetujui<<"\n"; // tulis status persetujuan
    f<<"+--------------------------------+\n\n"; // tulis footer dan baris kosong
}

void appendPetugas(const Petugas &p){ // fungsi untuk menambahkan data petugas ke file
    ofstream f("petugas.txt",ios::app); // buka file dalam mode append
    f<<"+--------------------------------+\n"; // tulis baris header
    f<<"|            PETUGAS             |\n"; // tulis judul bagian petugas
    f<<"+--------------------------------+\n"; // tulis baris pemisah
    f<<"| id_petugas : "<<p.id_petugas<<"\n"; // tulis ID petugas
    f<<"| nama : "<<p.nama<<"\n"; // tulis nama
    f<<"| password : "<<p.password<<"\n"; // tulis password
    f<<"| ttl : "<<p.ttl<<"\n"; // tulis tanggal lahir
    f<<"+--------------------------------+\n\n"; // tulis footer dan baris kosong
}

void appendPeminjaman(const Peminjaman &p){ // fungsi untuk menambahkan data peminjaman ke file
    ofstream f("peminjaman.txt",ios::app); // buka file dalam mode append
    f<<"+--------------------------------+\n"; // tulis baris header
    f<<"|           PEMINJAMAN           |\n"; // tulis judul bagian peminjaman
    f<<"+--------------------------------+\n"; // tulis baris pemisah
    f<<"| id_peminjaman : "<<p.id_peminjaman<<"\n"; // tulis ID peminjaman
    f<<"| id_anggota : "<<p.id_anggota<<"\n"; // tulis ID anggota
    f<<"| id_buku : "<<p.id_buku<<"\n"; // tulis ID buku
    f<<"| tanggal_pinjam : "<<p.tanggal_pinjam<<"\n"; // tulis tanggal pinjam
    f<<"| batas_waktu : "<<p.batas_waktu<<"\n"; // tulis batas waktu
    f<<"| tanggal_kembali : "<<p.tanggal_kembali<<"\n"; // tulis tanggal kembali
    f<<"| status : "<<p.status<<"\n"; // tulis status
    f<<"| denda : "<<p.denda<<"\n"; // tulis denda
    f<<"| payment_request : "<<p.payment_request<<"\n"; // tulis permintaan pembayaran
    f<<"+--------------------------------+\n\n"; // tulis footer dan baris kosong
}

// =====================================================
// LOAD
// =====================================================
// Fungsi untuk memuat data buku dari file buku.txt
void loadBuku(){
    ifstream f("buku.txt");
    if(!f) return;
    string line;
    while(getline(f,line)){
        if(line.find("| id_buku : ") != string::npos){
            Buku b;
            b.id_buku = line.substr(line.find(": ")+2);
            // Lewati jika ID sudah ada
            bool ada = false;
            for(int i=0;i<jumlahBuku;i++){
                if(buku[i].id_buku == b.id_buku){
                    ada = true;
                    break;
                }
            }
            if(ada) continue;
            getline(f,line); b.isbn = line.substr(line.find(": ")+2);
            getline(f,line); b.judul = line.substr(line.find(": ")+2);
            getline(f,line); b.pengarang = line.substr(line.find(": ")+2);
            getline(f,line); b.penerbit = line.substr(line.find(": ")+2);
            getline(f,line); b.tahun = line.substr(line.find(": ")+2);
            getline(f,line); b.stok = safe_stoi(line.substr(line.find(": ")+2));
            buku[jumlahBuku++] = b;
        }
    }
}

// Fungsi untuk memuat data anggota dari file anggota.txt
void loadAnggota(){
    ifstream f("anggota.txt");
    if(!f) return;
    string line;
    while(getline(f,line)){
        if(line.find("| id_anggota : ") != string::npos){
            Anggota a;
            a.id_anggota = line.substr(line.find(": ")+2);
            // Lewati jika ID sudah ada
            bool ada = false;
            for(int i=0;i<jumlahAnggota;i++){
                if(anggota[i].id_anggota == a.id_anggota){
                    ada = true;
                    break;
                }
            }
            if(ada) continue;
            getline(f,line); a.nama = line.substr(line.find(": ")+2);
            getline(f,line); a.password = line.substr(line.find(": ")+2);
            getline(f,line); a.ttl = line.substr(line.find(": ")+2);
            getline(f,line); a.disetujui = safe_stoi(line.substr(line.find(": ")+2));
            anggota[jumlahAnggota++] = a;
        }
    }
}

// Fungsi untuk memuat data petugas dari file petugas.txt
void loadPetugas(){
    ifstream f("petugas.txt");
    if(!f) return;
    string line;
    while(getline(f,line)){
        if(line.find("| id_petugas : ") != string::npos){
            Petugas p;
            p.id_petugas = line.substr(line.find(": ")+2);
            // Lewati jika ID sudah ada
            bool ada = false;
            for(int i=0;i<jumlahPetugas;i++){
                if(petugas[i].id_petugas == p.id_petugas){
                    ada = true;
                    break;
                }
            }
            if(ada) continue;
            getline(f,line); p.nama = line.substr(line.find(": ")+2);
            getline(f,line); p.password = line.substr(line.find(": ")+2);
            getline(f,line); p.ttl = line.substr(line.find(": ")+2);
            petugas[jumlahPetugas++] = p;
        }
    }
}

// Fungsi untuk memuat data peminjaman dari file peminjaman.txt
void loadPeminjaman(){
    ifstream f("peminjaman.txt");
    if(!f) return;
    string line;
    while(getline(f,line)){
        if(line.find("| id_peminjaman : ") != string::npos){
            Peminjaman p;
            p.id_peminjaman = line.substr(line.find(": ")+2);
            // Lewati jika ID sudah ada
            bool ada = false;
            for(int i=0;i<jumlahPinjam;i++){
                if(peminjaman[i].id_peminjaman == p.id_peminjaman){
                    ada = true;
                    break;
                }
            }
            if(ada) continue;
            getline(f,line); p.id_anggota = line.substr(line.find(": ")+2);
            getline(f,line); p.id_buku = line.substr(line.find(": ")+2);
            getline(f,line); p.tanggal_pinjam = line.substr(line.find(": ")+2);
            getline(f,line); p.batas_waktu = line.substr(line.find(": ")+2);
            getline(f,line); p.tanggal_kembali = line.substr(line.find(": ")+2);
            getline(f,line); p.status = safe_stoi(line.substr(line.find(": ")+2));
            getline(f,line); p.denda = safe_stol(line.substr(line.find(": ")+2));
            getline(f,line); p.payment_request = safe_stol(line.substr(line.find(": ")+2));
            peminjaman[jumlahPinjam++] = p;
        }
    }
}

// =====================================================
// PETUGAS – REVISI 1
// MENAMPILKAN DAFTAR ANGGOTA MENUNGGU (TANPA INPUT ID)
// =====================================================
void petugasSetujuiAnggota() { // fungsi untuk menyetujui pendaftaran anggota oleh petugas
    cout<<"\n=== Persetujuan Anggota ===\n"; // tampilkan header menu

    int daftar[300], c=0; // array untuk menyimpan indeks anggota menunggu, counter

    for(int i=0;i<jumlahAnggota;i++){ // loop melalui semua anggota
        if(anggota[i].disetujui==0){ // jika belum disetujui
            cout<<c+1<<". "<<anggota[i].id_anggota<<" | "<<anggota[i].nama<<"\n"; // tampilkan daftar
            daftar[c]=i; // simpan indeks
            c++; // increment counter
        }
    }

    if(c==0){ // jika tidak ada yang menunggu
        cout<<"Tidak ada pendaftaran menunggu.\n"; // pesan tidak ada
        return; // keluar fungsi
    }

    cout<<"Pilih nomor: "; // prompt pilihan
    string s; getline(cin,s); // baca input
    int p=safe_stoi(s); // konversi ke int

    if(p<1||p>c){ // jika pilihan tidak valid
        cout<<"Pilihan tidak valid.\n"; // pesan error
        return; // keluar
    }

    int idx = daftar[p-1]; // dapatkan indeks dari pilihan
    anggota[idx].disetujui = 1; // setujui anggota

    appendAnggota(anggota[idx]); // simpan ke file
    cout<<"Anggota disetujui.\n"; // pesan sukses
}

// =====================================================
// PETUGAS
// SETUJUI PEMINJAMAN
// =====================================================
void petugasProsesPinjam() { // fungsi untuk menyetujui request peminjaman oleh petugas
    cout<<"\n=== Persetujuan Peminjaman ===\n"; // tampilkan header menu

    int daftar[300], c=0; // array untuk menyimpan indeks peminjaman menunggu, counter

    for(int i=0;i<jumlahPinjam;i++){ // loop melalui semua peminjaman
        if(peminjaman[i].status==2){ // jika status request peminjaman
            cout<<c+1<<". "<<peminjaman[i].id_peminjaman // tampilkan daftar
                <<" | Anggota: "<<peminjaman[i].id_anggota
                <<" | Buku: "<<peminjaman[i].id_buku<<"\n";
            daftar[c]=i; // simpan indeks
            c++; // increment counter
        }
    }

    if(c==0){ // jika tidak ada request
        cout<<"Tidak ada request peminjaman.\n"; // pesan tidak ada
        return; // keluar fungsi
    }

    cout<<"Pilih nomor: "; // prompt pilihan
    string s; getline(cin,s); // baca input
    int p=safe_stoi(s); // konversi ke int

    if(p<1||p>c){ // jika pilihan tidak valid
        cout<<"Pilihan tidak valid.\n"; // pesan error
        return; // keluar
    }

    int idx = daftar[p-1]; // dapatkan indeks dari pilihan

    string batas = readDate("Masukkan tanggal batas waktu (YYYY-MM-DD): "); // baca tanggal batas

    peminjaman[idx].tanggal_pinjam = today(); // set tanggal pinjam ke hari ini
    peminjaman[idx].batas_waktu = batas; // set batas waktu
    peminjaman[idx].status = 1; // set status ke aktif

    int idxB = findBuku(peminjaman[idx].id_buku); // cari indeks buku
    buku[idxB].stok--; // kurangi stok buku

    appendPeminjaman(peminjaman[idx]); // simpan peminjaman ke file
    appendBuku(buku[idxB]); // simpan buku ke file

    cout<<"Peminjaman disetujui.\n"; // pesan sukses
}

// =====================================================
// PETUGAS
// SETUJUI PENGEMBALIAN
// =====================================================
void petugasProsesKembali() { // fungsi untuk menyetujui request pengembalian oleh petugas
    cout<<"\n=== Persetujuan Pengembalian ===\n"; // tampilkan header menu

    int daftar[300], c=0; // array untuk menyimpan indeks peminjaman menunggu, counter

    for(int i=0;i<jumlahPinjam;i++){ // loop melalui semua peminjaman
        if(peminjaman[i].status==3){ // jika status request pengembalian
            int idxA = findAnggota(peminjaman[i].id_anggota); // cari indeks anggota
            int idxB = findBuku(peminjaman[i].id_buku); // cari indeks buku
            cout<<c+1<<". "<<peminjaman[i].id_peminjaman // tampilkan daftar
                <<" | Anggota: "<<peminjaman[i].id_anggota<<" - "<<anggota[idxA].nama
                <<" | Buku: "<<buku[idxB].isbn<<" - "<<buku[idxB].judul<<"\n";
            daftar[c]=i; // simpan indeks
            c++; // increment counter
        }
    }

    if(c==0){ // jika tidak ada request
        cout<<"Tidak ada request pengembalian.\n"; // pesan tidak ada
        return; // keluar fungsi
    }

    cout<<"Pilih nomor: "; // prompt pilihan
    string s; getline(cin,s); // baca input
    int p=safe_stoi(s); // konversi ke int

    if(p<1||p>c){ // jika pilihan tidak valid
        cout<<"Pilihan tidak valid.\n"; // pesan error
        return; // keluar
    }

    int idx = daftar[p-1]; // dapatkan indeks dari pilihan

    string kembali = readDate("Masukkan tanggal kembali (YYYY-MM-DD): "); // baca tanggal kembali
    if (kembali < peminjaman[idx].tanggal_pinjam) { // jika tanggal kembali sebelum pinjam
        cout << "Tanggal kembali tidak boleh sebelum tanggal pinjam.\n"; // pesan error
        return; // keluar
    }
    peminjaman[idx].tanggal_kembali = kembali; // set tanggal kembali

    int a = safe_stoi(kembali.substr(8,2)); // ekstrak hari kembali
    int b = safe_stoi(peminjaman[idx].batas_waktu.substr(8,2)); // ekstrak hari batas
    int sel = a - b; // hitung selisih hari
    peminjaman[idx].denda = (sel>0? ((sel + 6) / 7) * 1000 : 0); // hitung denda

    peminjaman[idx].status=0; // set status ke selesai

    int idxB = findBuku(peminjaman[idx].id_buku); // cari indeks buku
    buku[idxB].stok++; // tambah stok buku

    appendPeminjaman(peminjaman[idx]); // simpan peminjaman ke file
    appendBuku(buku[idxB]); // simpan buku ke file

    cout<<"Pengembalian diproses. Denda: "<<peminjaman[idx].denda<<"\n"; // pesan sukses
}

// =====================================================
// PETUGAS
// SETUJUI PEMBAYARAN DENDA
// =====================================================
void petugasSetujuiDenda(){ // fungsi untuk menyetujui pembayaran denda oleh petugas
    cout<<"\n=== Persetujuan Pembayaran Denda ===\n"; // tampilkan header menu

    int daftar[300], c=0; // array untuk menyimpan indeks peminjaman dengan request bayar, counter

    for(int i=0;i<jumlahPinjam;i++){ // loop melalui semua peminjaman
        if(peminjaman[i].payment_request>0){ // jika ada request pembayaran
            cout<<c+1<<". "<<peminjaman[i].id_peminjaman // tampilkan daftar
                <<" | Anggota: "<<peminjaman[i].id_anggota
                <<" | Denda: "<<peminjaman[i].denda
                <<" | Request Bayar: "<<peminjaman[i].payment_request<<"\n";
            daftar[c]=i; // simpan indeks
            c++; // increment counter
        }
    }

    if(c==0){ // jika tidak ada request
        cout<<"Tidak ada pembayaran menunggu.\n"; // pesan tidak ada
        return; // keluar fungsi
    }

    cout<<"Pilih nomor pembayaran: "; // prompt pilihan
    string s; getline(cin,s); // baca input
    int p=safe_stoi(s); // konversi ke int

    if(p<1||p>c){ // jika pilihan tidak valid
        cout<<"Pilihan tidak valid.\n"; // pesan error
        return; // keluar
    }

    int idx=daftar[p-1]; // dapatkan indeks dari pilihan

    cout<<"Setujui pembayaran? (y/n): "; // prompt konfirmasi
    string yn; getline(cin,yn); // baca input

    if(yn=="y" || yn=="Y"){ // jika setuju
        peminjaman[idx].denda -= peminjaman[idx].payment_request; // kurangi denda
        if(peminjaman[idx].denda <= 0) peminjaman[idx].denda = 0; // pastikan tidak negatif
        peminjaman[idx].payment_request = 0; // reset request
        cout<<"Pembayaran denda disetujui.\n"; // pesan sukses
    } else { // jika tolak
        peminjaman[idx].payment_request = 0; // reset request
        cout<<"Pembayaran denda ditolak.\n"; // pesan tolak
    }

    appendPeminjaman(peminjaman[idx]); // simpan ke file
}

// =====================================================
// REGISTRASI PETUGAS
// =====================================================
void daftarPetugas(){
    cout<<"\n=== Daftar Petugas ===\n";

    Petugas p;
    cout<<"Nama: "; getline(cin,p.nama);

    int day, month, year;
    while(true){
    cout<<"Tahun lahir: ";
    string ys; getline(cin,ys);
    year = safe_stoi(ys);
        if(year < 1900 || year > 2100){
            cout<<"Tahun tidak valid.\n";
            continue;
        }
        cout<<"Bulan lahir (1-12): ";
        string ms; getline(cin,ms);
        month = safe_stoi(ms);
        if(month < 1 || month > 12){
            cout<<"Bulan tidak valid.\n";
            continue;
        }
        cout<<"Tanggal lahir: ";
        string ds; getline(cin,ds);
        day = safe_stoi(ds);

        int maxd = 31;
        if(month==4 || month==6 || month==9 || month==11) maxd=30;
        if(month==2) maxd = isLeap(year) ? 29 : 28;
        if(day < 1 || day > maxd){
            cout<<"Tanggal tidak valid.\n";
            continue;
        }
        break;
    }
    char buf[11];
    sprintf(buf, "%04d-%02d-%02d", year, month, day);
    p.ttl = buf;

    cout<<"Password: "; getline(cin,p.password);

    p.id_petugas = genIDPetugas();

    petugas[jumlahPetugas++] = p;
    appendPetugas(p);

    cout<<"Petugas terdaftar. ID: "<<p.id_petugas<<"\n";
}

// =====================================================
// LOGIN PETUGAS
// =====================================================
bool loginPetugas(string &nama,string&id){
    cout<<"\n=== Login Petugas ===\n";

    string i,n,p;
    cout<<"ID Petugas: "; getline(cin,i);
    cout<<"Nama: "; getline(cin,n);
    cout<<"Password: "; getline(cin,p);

    int idx = findPetugas(i);
    if(idx==-1){
        cout<<"ID tidak ditemukan.\n"; return false;
    }
    if(petugas[idx].nama!=n || petugas[idx].password!=p){
        cout<<"Nama atau password salah.\n"; return false;
    }

    nama=n; id=i;
    return true;
}

// =====================================================
// REGISTRASI ANGGOTA
// =====================================================
void requestDaftarAnggota(){
    cout<<"\n=== Pendaftaran Anggota ===\n";

    Anggota a;
    cout<<"Nama: "; getline(cin,a.nama);

    int day, month, year;
    while(true){
        cout<<"Tahun lahir: ";
        string ys; getline(cin,ys);
        year = safe_stoi(ys);
        if(year < 1900 || year > 2100){
            cout<<"Tahun tidak valid.\n";
            continue;
        }
        cout<<"Bulan lahir (1-12): ";
        string ms; getline(cin,ms);
        month = safe_stoi(ms);
        if(month < 1 || month > 12){
            cout<<"Bulan tidak valid.\n";
            continue;
        }
        cout<<"Tanggal lahir: ";
        string ds; getline(cin,ds);
        day = safe_stoi(ds);

        int maxd = 31;
        if(month==4 || month==6 || month==9 || month==11) maxd=30;
        if(month==2) maxd = isLeap(year) ? 29 : 28;
        if(day < 1 || day > maxd){
            cout<<"Tanggal tidak valid.\n";
            continue;
        }
        break;
    }
    char buf[11];
    sprintf(buf, "%04d-%02d-%02d", year, month, day);
    a.ttl = buf;

    cout<<"Password: "; getline(cin,a.password);
    
    a.id_anggota = genIDAnggota();
    a.disetujui = 0;

    anggota[jumlahAnggota++] = a;

    cout<<"Pendaftaran dikirim. ID Anggota: "<<a.id_anggota<<"\n";
}

// =====================================================
// LOGIN ANGGOTA
// =====================================================
bool loginAnggota(string &nama,string&id){
    cout<<"\n=== Login Anggota ===\n";

    string i,n,p;
    cout<<"ID Anggota: "; getline(cin,i);
    cout<<"Nama: "; getline(cin,n);
    cout<<"Password : "; getline(cin,p);

    int idx=findAnggota(i);
    if(idx==-1){
        cout<<"ID tidak ditemukan.\n"; return false;
    }
    if(anggota[idx].disetujui==0){
        cout<<"Akun belum disetujui petugas.\n"; return false;
    }
    if(anggota[idx].nama!=n || anggota[idx].password!=p){
        cout<<"Nama atau password salah.\n"; return false;
    }

    nama=n; id=i;
    return true;
}

// =====================================================
// PETUGAS INPUT BUKU
// =====================================================
void petugasInputBuku(){
    cout<<"\n=== Input Buku ===\n";

    Buku b;
    b.id_buku = genIDBuku();

    cout<<"Judul: "; getline(cin,b.judul);
    cout<<"ISBN: "; getline(cin,b.isbn);
    cout<<"Pengarang: "; getline(cin,b.pengarang);
    cout<<"Penerbit: "; getline(cin,b.penerbit);
    cout<<"Tahun: "; getline(cin,b.tahun);

    string st;
    cout<<"Stok: "; getline(cin,st);
    b.stok = safe_stoi(st);

    buku[jumlahBuku++] = b;
    appendBuku(b);

    cout<<"Buku ditambahkan. ID: "<<b.id_buku<<"\n";
}

// =====================================================
// REQUEST PINJAM
// =====================================================
void anggotaRequestPinjam(const string &idA){
    cout<<"\n=== Request Peminjaman ===\n";

    cout<<"Daftar Buku Tersedia:\n";
    for(int i=0;i<jumlahBuku;i++){
        cout<<i+1<<". Judul: "<<buku[i].judul<<" | ID: "<<buku[i].id_buku<<" | ISBN: "<<buku[i].isbn<<" | Stok: "<<buku[i].stok<<"\n";
    }

    int aktif = 0;
    for(int i=0;i<jumlahPinjam;i++){
        if(peminjaman[i].id_anggota==idA && peminjaman[i].status==1) aktif++;
    }
    if(aktif >=10){
        cout<<"Batas peminjaman 10 buku tercapai.\n";
        return;
    }

    string idB;
    cout<<"ID Buku: ";
    getline(cin,idB);

    int idx=findBuku(idB);
    if(idx==-1){ cout<<"Buku tidak ditemukan.\n"; return;}
    if(buku[idx].stok<=0){ cout<<"Stok habis.\n"; return;}

    Peminjaman p;
    p.id_peminjaman = genIDPeminjaman();
    p.id_anggota=idA;
    p.id_buku=idB;
    p.tanggal_pinjam="REQUEST";
    p.batas_waktu="-";
    p.tanggal_kembali="-";
    p.status=2;
    p.denda=0;

    peminjaman[jumlahPinjam++] = p;
    appendPeminjaman(p);

    cout<<"Request dikirim. ID: "<<p.id_peminjaman<<"\n";
}

// =====================================================
// REQUEST KEMBALI
// =====================================================
void anggotaRequestKembali(const string&idA){
    cout<<"\n=== Request Pengembalian ===\n";

    int daftar[400], c=0;

    for(int i=0;i<jumlahPinjam;i++){
        if(peminjaman[i].id_anggota==idA && peminjaman[i].status==1){
            int idxB = findBuku(peminjaman[i].id_buku);
            cout<<c+1<<". Judul: "<<buku[idxB].judul<<" | ID Buku: "<<peminjaman[i].id_buku<<" | Batas Waktu: "<<peminjaman[i].batas_waktu<<"\n";
            daftar[c]=i;
            c++;
        }
    }

    if(c==0){
        cout<<"Tidak ada buku yang sedang dipinjam.\n";
        return;
    }

    cout<<"Pilih nomor buku yang akan dikembalikan: ";
    string s; getline(cin,s);
    int p=safe_stoi(s);

    if(p<1||p>c){
        cout<<"Pilihan tidak valid.\n";
        return;
    }

    int idx = daftar[p-1];
    peminjaman[idx].status=3;
    appendPeminjaman(peminjaman[idx]);
    cout<<"Request dikirim.\n";
}

// =====================================================
// LIHAT DENDA
// =====================================================
void anggotaLihatDenda(const string&idA){
    cout<<"\n=== Denda ===\n";
    long total=0;

    for(int i=0;i<jumlahPinjam;i++){
        if(peminjaman[i].id_anggota==idA && peminjaman[i].denda>0){
            cout<<"ID: "<<peminjaman[i].id_peminjaman
                <<" | Denda: "<<peminjaman[i].denda<<"\n";
            total+=peminjaman[i].denda;
        }
    }

    cout<<"Total denda: "<<total<<"\n";
}

// =====================================================
// MENU PETUGAS
// =====================================================
void menuPetugas(const string&nama,const string&id){
    while(true){
        cout<<"\n=== MENU PETUGAS ("<<nama<<") ===\n";
        cout<<"1. Input Buku\n";
        cout<<"2. Setujui Anggota\n";
        cout<<"3. Setujui Peminjaman\n";
        cout<<"4. Setujui Pengembalian\n";
        cout<<"5. Setujui Pembayaran Denda\n";
        cout<<"0. Logout\n";
        cout<<"Pilih: ";

        string s; getline(cin,s);

        if(s=="1") petugasInputBuku();
        else if(s=="2") petugasSetujuiAnggota();
        else if(s=="3") petugasProsesPinjam();
        else if(s=="4") petugasProsesKembali();
        else if(s=="5") petugasSetujuiDenda();
        else if(s=="0") return;
        else cout<<"Tidak valid.\n";
    }
}

// =====================================================
// BAYAR DENDA
// =====================================================
void anggotaBayarDenda(const string&idA){
    cout<<"\n=== Bayar Denda ===\n";

    int daftar[400], c=0;

    for(int i=0;i<jumlahPinjam;i++){
        if(peminjaman[i].id_anggota==idA && peminjaman[i].denda>0){
            cout<<c+1<<". ID: "<<peminjaman[i].id_peminjaman
                <<" | Denda: "<<peminjaman[i].denda<<"\n";
            daftar[c]=i;
            c++;
        }
    }

    if(c==0){
        cout<<"Tidak ada denda.\n";
        return;
    }

    cout<<"Pilih nomor denda yang akan dibayar: ";
    string s; getline(cin,s);
    int p=safe_stoi(s);

    if(p<1||p>c){
        cout<<"Pilihan tidak valid.\n";
        return;
    }

    int idx = daftar[p-1];

    cout<<"Jumlah bayar (maksimal "<<peminjaman[idx].denda<<"): ";
    string bayarStr; getline(cin,bayarStr);
    long bayar = safe_stol(bayarStr);

    if(bayar <=0 || bayar > peminjaman[idx].denda){
        cout<<"Jumlah tidak valid.\n";
        return;
    }

    peminjaman[idx].payment_request = bayar;
    appendPeminjaman(peminjaman[idx]);

    cout<<"Request pembayaran dikirim.\n";
}

// =====================================================
// MENU ANGGOTA
// =====================================================
void menuAnggota(const string&nama,const string&id){
    while(true){
        cout<<"\n=== MENU ANGGOTA ("<<nama<<") ===\n";
        cout<<"1. Request Pinjam\n";
        cout<<"2. Request Pengembalian\n";
        cout<<"3. Lihat Denda\n";
        cout<<"4. Bayar Denda\n";
        cout<<"0. Logout\n";

        cout<<"Pilih: ";
        string s; getline(cin,s);

        if(s=="1") anggotaRequestPinjam(id);
        else if(s=="2") anggotaRequestKembali(id);
        else if(s=="3") anggotaLihatDenda(id);
        else if(s=="4") anggotaBayarDenda(id);
        else if(s=="0") return;
        else cout<<"Tidak valid.\n";
    }
}

// =====================================================
// MAIN MENU
// =====================================================
// Fungsi utama program yang menjalankan sistem informasi perpustakaan
int main(){
    srand(time(NULL));

    loadBuku();
    loadAnggota();
    loadPetugas();
    loadPeminjaman();

    while(true){
        cout<<"\n=== SISTEM INFORMASI PERPUSTAKAAN ===\n";
        cout<<"1. Petugas\n";
        cout<<"2. Anggota\n";
        cout<<"0. Keluar\n";
        cout<<"Pilih: ";

        string p; getline(cin,p);

        if(p=="1"){
            while(true){
                cout<<"\n=== PETUGAS ===\n";
                cout<<"1. Login\n";
                cout<<"2. Daftar Petugas\n";
                cout<<"0. Kembali\n";
                cout<<"Pilih: ";
                string x; getline(cin,x);

                if(x=="1"){
                    string n,i;
                    if(loginPetugas(n,i))
                        menuPetugas(n,i);
                }
                else if(x=="2") daftarPetugas();
                else if(x=="0") break;
                else cout<<"Tidak valid.\n";
            }
        }
        else if(p=="2"){
            while(true){
                cout<<"\n=== ANGGOTA ===\n";
                cout<<"1. Login\n";
                cout<<"2. Daftar\n";
                cout<<"0. Kembali\n";
                cout<<"Pilih: ";

                string x; getline(cin,x);

                if(x=="1"){
                    string n,i;
                    if(loginAnggota(n,i))
                        menuAnggota(n,i);
                }
                else if(x=="2") requestDaftarAnggota();
                else if(x=="0") break;
                else cout<<"Tidak valid.\n";
            }
        }
        else if(p=="0"){
            cout<<"Keluar...\n";
            return 0;
        }
        else cout<<"Tidak valid.\n";
    }
}
