#include <iostream>
#include <fstream>
#include <string>
using namespace std;

//1. Fatur
//2. Malikha
//3. Lina
//4. Keisya
//1 STRUCT Node untuk Linked List lagu
struct lagu{
    string judul;
    string penyanyi;
    string genre;
    int durasi; 
    bool favorit; 
    lagu* next; //pointer ke node berikutnya(Linked List)
};

//1
struct playlist{
    string nama;
    lagu* head_lagu; //pointer ke lagu pertama dalam playlist (head dari linked list lagu)
    playlist* next;  //pointer ke node playlist berikutnya
};


//3 FUNGSI UTAMA deklarasi
void tekanEnter();
int hitungJumlahLagu(lagu* head);
void tampilanLagu(lagu* head);
void tampilkanLaguFavorit(lagu* head);
void tandaiLaguFavorit(lagu* head, int jumlahlagu);
void cariLaguByPenyanyi(lagu* head_lagu);
void cariLaguByGenre(lagu* head_lagu);
void cariLaguByJudul(lagu* head_lagu);
void lihatIsiPlaylist(playlist* head_playlist);
void tambahPlaylistBaru(playlist* &head_playlist);
void buatDatabaseDefault(const string &namaFile); 
void loadDatabaseLagu(lagu* &head_lagu, const string &namaFile); 
void tambahLaguKePlaylist(lagu* head_lagu, playlist* head_playlist);
void loadSemuaPlaylist(playlist* &head_playlist, const string &namaFile); 

//FUNGSI KEDUA bagian lagu linked list
//1 Fungsi swap dimana akan menukar isi linked list lagu 1 dan lagu 2
void swap(lagu* lagu1, lagu* lagu2){
    string temp_judul = lagu1->judul;
    string temp_penyanyi = lagu1->penyanyi;
    string temp_genre = lagu1->genre;
    int temp_durasi = lagu1->durasi;
    bool temp_favorit = lagu1->favorit;

    lagu1->judul = lagu2->judul;
    lagu1->penyanyi = lagu2->penyanyi;
    lagu1->genre = lagu2->genre;
    lagu1->durasi = lagu2->durasi;
    lagu1->favorit = lagu2->favorit;
    
    lagu2->judul = temp_judul;
    lagu2->penyanyi = temp_penyanyi;
    lagu2->genre = temp_genre;
    lagu2->durasi = temp_durasi;
    lagu2->favorit = temp_favorit;
}

//1 FUngsi untuk Melakukan sorting dimana menggunakan bubble sort 
void sort_lagu(playlist* &head){
    playlist* temp = head;

    lagu* current = temp->head_lagu;

    if(current==nullptr || current->next==nullptr){
        cout << "playlist hanya berisi 1 lagu atau masih kosong" << endl;
    }else{
        while(current!=nullptr){
            lagu* index=current->next;//memilih linked linklist kedua
            while(index!=nullptr){
                if(current->judul > index->judul){//cek judul linklist pertama dan kedua
                    swap(current,index);
                }
                index=index->next;//maju ke linklist kedua berikutnya
            }
            current=current->next;//maju ke linklist pertama berikutnya
        }
    }
}

//2 Fungsi menampilkan lagu favorit
void tampilkanLaguFavorit(lagu* head) {
    // Cek apakah ada lagu favorit atau tidak
    if (head == nullptr) {
        cout << "\nBelum ada lagu favorit.\n";
        return;
    }
    int count = 0; // inisialisasi counter
    lagu* p = head; // pointer untuk traversal linked list 'p' akan bergerak dari node pertama ke node berikutnya

    //Looping selama pointer tidak mencapai akhir (nullptr)
    while (p != nullptr) {
        //cek apakah lagu favorit
        if (p->favorit) {  //p->favorit adalah flag(true/false) boolean
            count++;
            cout << count << ". " << p->judul << " - " << p->penyanyi 
                 << " | " << p->genre << " | " << p->durasi << "s\n";
        }
        p = p->next; //pindah ke lagu berikutnya
    }
    //kondisi jika tidak ada lagu favorit
    if (count == 0) {
        cout << "\nBelum ada lagu favorit.\n";
    }
}

//3 Fungsi menampilkan semua lagu favorit
void tampilanLagu(lagu* head) {
    if (head == nullptr) { // Jika tidak ada lagu
        cout << "\nBelum ada lagu yang tersimpan.\n";
        return;
    }

    cout << "\n--- Daftar Lagu ---\n";
    lagu* current = head; // Pointer untuk traversal
    int count = 1;

    // Menelusuri Linked List
    while (current != nullptr) {
        cout << count++ << ". Judul: " << current->judul
             << " | Penyanyi: " << current->penyanyi
             << " | Genre: " << current->genre
             << " | Durasi: " << current->durasi << "s "
             << (current->favorit ? "[FAVORIT]" : "") // Menampilkan status favorit
             << endl;

        current = current->next; // Pindah ke node berikutnya
    }
}

//2 Fungsi menandai lagu favorit
void tandaiLaguFavorit(lagu* head, int jumlahlagu){
    tampilanLagu(head);     //tampilkan semua lagu 
    cout << "\nMasukkan nomor lagu untuk tandai/hapus favorit\n(ketik 0 untuk batal): ";
    int pilih;
    cin >> pilih;
    // mengecek input valid atau tidak
    if (pilih < 1 || pilih > jumlahlagu) {   //jika input kurang dari 1 atau lebih dari jumlah lagu
        cout << "\nPilihan tidak valid.\n";
        return;
    }
    int count = 0;           // inisialisasi counter
    lagu* p = head;         // pointer untuk traversal linked list 
    //Looping sampai menemukan lagu yang dipilih
    while (p != nullptr && count < pilih - 1) {  //p tidak null dan count kurang dari pilih-1
        p = p->next;  //pindah ke lagu berikutnya
        count++;
    }
    //kondisi untuk mengubah status favorit
    if (p != nullptr) {   //jika p tidak null
        //membalikkan status favorit, kalo blm jadi fav kalo udah jadi engga fav
        p->favorit = !p->favorit; 
        cout << "\n" << p->judul << " sekarang " << (p->favorit ? "favorit" : "tidak favorit") << ".\n";
    }
}

//1 Fungsi membuat node lagu baru
lagu* buatLaguBaru(string judul, string penyanyi, string genre, int durasi, bool favorit) {
    lagu* baru = new lagu;  // Alokasi memori untuk node baru
    baru->judul = judul;
    baru->penyanyi = penyanyi;
    baru->genre = genre;
    baru->durasi = durasi;
    baru->favorit = favorit;
    baru->next = nullptr; // Node baru selalu menunjuk ke null
    return baru;
}

//3 Menambahkan lagu ke linked list lagu
void menambahkanLagu(lagu* &head) {
    string judul, namaPenyanyi, genre;
    int durasiLagu;

    cout << "\n--- Menambahkan Lagu Baru ---\n";
    cin.ignore(); //Menghapus sisa input agar getline tidak ter-skip

    cout << "Masukkan Judul Lagu    : ";
    getline(cin, judul);

    cout << "Masukkan Nama Penyanyi : ";
    getline(cin, namaPenyanyi);

    cout << "Masukkan Genre Lagu    : ";
    getline(cin, genre);

    cout << "Masukkan Durasi (detik) : ";
    while (!(cin >> durasiLagu) || durasiLagu <= 0) {
        cout << "Durasi tidak valid. Masukkan angka > 0: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    lagu* laguBaru = buatLaguBaru(judul, namaPenyanyi, genre, durasiLagu, false);
    laguBaru->next = head;
    head = laguBaru;

    cout << "\nLagu \"" << judul << "\" berhasil ditambahkan!\n";
}

//3 Fungsi menghapus lagu
void menghapuslagu(lagu* &head) {
    if (head == nullptr) { // Jika tidak ada lagu
        cout << "\nTidak ada lagu untuk dihapus.\n";
        return;
    }

    tampilanLagu(head); // Tampilkan daftar lagu sebelum hapus
    cout << "\nMasukkan judul lagu yang ingin dihapus: ";

    string judulHapus;
    cin.ignore();
    getline(cin, judulHapus);

    lagu* current = head;
    lagu* prev = nullptr;

    // Menelusuri Linked List sampai menemukan judul yang sesuai
    while (current != nullptr) {
        if (current->judul == judulHapus) { // Jika ditemukan
            if (prev == nullptr) {
                head = current->next; // Jika lagu berada di head
            } else {
                prev->next = current->next; // Menghapus node di tengah / akhir
            }
            delete current; // Hapus node dari memori
            cout << "\nLagu \"" << judulHapus << "\" berhasil dihapus!\n";
            return;
        }
        prev = current; // Geser pointer prev
        current = current->next; // Geser pointer current
    }

    cout << "\nLagu dengan judul \"" << judulHapus << "\" tidak ditemukan.\n";
}

//4 Fungsi mencari lagu berdasarkan judul
lagu* carilagu(lagu* head, const string judulCari){ //pointer balik ke head lagu, readonly judul yang dicari
    lagu* temp = head; //temp diinisialisasi ke head
    while (temp != nullptr){
        if (temp->judul == judulCari) return temp;
        temp = temp->next; //gak cocok
    }
    return nullptr;
}

//1 
void tampilkanDetailLagu(lagu* datalagu) {
    if (datalagu == nullptr) {
        cout << "\nLagu tidak ditemukan.\n";
        return;
    }
    cout << "\nJudul   : " << datalagu->judul << "\n";
    cout << "Penyanyi: " << datalagu->penyanyi << "\n";
    cout << "Genre   : " << datalagu->genre << "\n";
    cout << "Durasi  : " << datalagu->durasi << " detik\n";
    cout << "Favorit : " << (datalagu->favorit ? "Ya" : "Tidak") << "\n";
}

//2 Fungsi menampilkan menu edit
void tampilkanMenuEdit(){
    cout << "\n--- Menu Edit ---\n";
    cout << "1. Edit Judul\n";
    cout << "2. Edit Penyanyi\n";
    cout << "3. Edit Genre\n";
    cout << "4. Edit Durasi\n";
    cout << "0. Batal\n";
    cout << "Pilih: ";
}

//2 Fungsi memilih genre
string pilihGenre(){   
    cout << "\nGenre tersedia:\n";
    cout << "1. Pop\n";
    cout << "2. Rock\n";
    cout << "3. Jazz\n";
    cout << "4. Classical\n";
    cout << "5. Lainnya\n";
    cout << "Pilih: ";
    int pilih;              //variabel untuk menyimpan pilihan genre
    cin >> pilih;           //membaca input pilihan genre
    cin.ignore();
    
    //mengembalikan genre berdasarkan pilihan
    // return string genre yang dipilih
    switch(pilih) {
        case 1: return "Pop";
        case 2: return "Rock";
        case 3: return "Jazz";
        case 4: return "Classical";
        default: 
            cout << "Masukkan genre custom: ";
            string custom;          //variabel untuk genre custom
            getline(cin, custom);   //membaca input genre custom
            return custom;          //kembalikan genre custom
    }
}

//2 Fungsi mengedit data lagu
void editlagu(lagu* &head){
    if (head == nullptr){ //cek apakah database lagu kosong
        cout << "\nDaftar lagu kosong!\n";
        return;
    }

    //minta input judul lagu yang ingin diedit
    string judulCari;   
    cout << "\nMasukkan judul lagu yang ingin diedit: ";
    cin.ignore();
    getline(cin, judulCari); 

    lagu* laguEdit = carilagu(head, judulCari);   //cari lagu di database

    if (laguEdit == nullptr){    //cek apakah lagu ditemukan
        cout << "\nLagu tidak ditemukan!\n";
        return;
    }

    //tampilkan detail lagu saat ini
    cout << "\nData Lagu saat ini:\n";
    tampilkanDetailLagu(laguEdit);

    int pilihan;
    tampilkanMenuEdit();
    cin >> pilihan;
    cin.ignore();

    //proses edit berdasarkan pilihan
    switch(pilihan){
        case 1:{
            string judulBaru;  //variabel untuk judul baru
            cout << "Masukkan judul baru: ";
            getline(cin, judulBaru);
            laguEdit->judul = judulBaru;   //update judul
            cout << "\nJudul berhasil diubah!\n";
            break;
        }
        case 2:{
            string penyanyiBaru;  //variabel untuk penyanyi baru
            cout << "Masukkan nama penyanyi baru: ";
            getline(cin, penyanyiBaru);
            laguEdit->penyanyi = penyanyiBaru; //update penyanyi
            cout << "\nPenyanyi berhasil diubah!\n";
            break;
        }
        case 3:{
            string genreBaru = pilihGenre();  //memanggil fungsi pilihGenre
            laguEdit->genre = genreBaru;       //update genre
            cout << "\nGenre berhasil diubah!\n";
            break;
        }
        case 4:{
            int durasiBar;                              //variabel untuk durasi baru 
            cout << "Masukkan durasi baru (detik): ";
            cin >> durasiBar;
            //validasi durasi
            if(durasiBar > 0) {  //cek durasi lebih dari 0
                laguEdit->durasi = durasiBar;   //update durasi
                cout << "\nDurasi berhasil diubah!\n";
            } else {  
                cout << "\nDurasi tidak valid!\n";
            }
            break;
        }
        default:
            cout << "\nBatal.\n";
    }
}

//4 Buat enter, hapus input sisa
void tekanEnter() { //jeda enter
    cout << "\nTekan Enter untuk kembali...";
    cin.ignore();
    cin.get();
}

//2 Fungsi menghitung jumlah lagu
int hitungJumlahLagu(lagu* head) {
    int count = 0;          // inisialisasi counter
    lagu* p = head;         // pointer untuk traversal linked list 'p' akan bergerak dari node pertama ke node berikutnya
    //Looping selama pointer tidak mencapai akhir (nullptr)
    while (p != nullptr) {
        count++;
        p = p->next;   //pindah ke lagu berikutnya
    }
    return count;
}

//4 Menu Discover
void menuDiscover(lagu* head_lagu, playlist* &head_playlist) { //menunjuk pointer head_lagu dan head_playlist
    bool ulang = true; //loop
    while (ulang) { //true
        cout << "\n=== DISCOVER ===\n";
        cout << "1. Lihat Semua Lagu\n";
        cout << "2. Cari by Artist\n";
        cout << "3. Cari by Genre\n";
        cout << "4. Cari by Judul\n";
        cout << "0. Kembali ke Main Menu\n";
        cout << "Pilih: ";
        int pilih;
        cin >> pilih;

        if (cin.fail()) { //cek input bukan angka
            cin.clear(); //bersihin error
            cin.ignore(1000, '\n'); //sampai ketemu enter
            cout << "\nInput tidak valid.\n";
            continue;
        }

        switch (pilih) {
            case 1:
                tampilanLagu(head_lagu);
                tekanEnter();
                break;
            case 2:
                cariLaguByPenyanyi(head_lagu);
                break;
            case 3:
                cariLaguByGenre(head_lagu);
                break;
            case 4:
                cariLaguByJudul(head_lagu);
                break;
            case 0:
                ulang = false;
                break;
            default:
                cout << "\nPilihan di luar menu.\n";
                break;
        }
    }
}

//4 Cari lagu berdasarkan penyanyi
void cariLaguByPenyanyi(lagu* head_lagu) { //pointer ke head_lagu/awal linked list lagu
    cin.ignore(); //input sblumnya dibersihkan
    cout << "\nMasukkan nama penyanyi: ";
    string key; //simpan keyword penyanyi
    getline(cin, key); //baca input penyanyi

    lagu* current = head_lagu; //pakai pointer current mulai dari head_lagu
    int count = 0; //dari awal 0, buat nampung jumlah hasil pencarian
    cout << "\nHasil pencarian penyanyi \"" << key << "\":\n";
    while (current != nullptr) { //selama current tidak null
        if (current->penyanyi == key) { //cek apakah genre sesuai
            count++;
            cout << count << ". Judul: " << current->judul //kalo ketemu
                 << " | Penyanyi: " << current->penyanyi
                 << " | Genre: " << current->genre
                 << " | Durasi: " << current->durasi << "s"
                 << (current->favorit ? " [FAVORIT]" : "")
                 << endl;
        }
        current = current->next; //lanjut ke lagu berikutnya
    }

    if (count == 0) {
        cout << "Penyanyi tidak ditemukan.\n";
    }
    tekanEnter();
}

//4 Cari lagu berdasarkan genre
void cariLaguByGenre(lagu* head_lagu) {
    cin.ignore();
    cout << "\nMasukkan genre yang ingin dicari (Pop/Rock/Jazz/Classical/Lainnya): ";
    string key; 
    getline(cin, key);

    lagu* current = head_lagu;
    int count = 0;
    cout << "\nHasil pencarian genre \"" << key << "\":\n";
    while (current != nullptr) {
        if (current->genre == key) {
            count++;
            cout << count << ". Judul: " << current->judul
                 << " | Penyanyi: " << current->penyanyi
                 << " | Genre: " << current->genre
                 << " | Durasi: " << current->durasi << "s"
                 << (current->favorit ? " [FAVORIT]" : "")
                 << endl;
        }
        current = current->next;
    }

    if (count == 0) {
        cout << "Tidak ada lagu dengan genre itu.\n";
    }
    tekanEnter();
}

//4 Cari lagu berdasarkan judul
void cariLaguByJudul(lagu* head_lagu) {
    cin.ignore();
    cout << "\nMasukkan kata yang ada di judul lagu: ";
    string key;
    getline(cin, key);

    lagu* current = head_lagu;
    int count = 0;
    cout << "\nHasil pencarian judul mengandung \"" << key << "\":\n";
    while (current != nullptr) {
        if (current->judul == key) {
            count++;
            cout << count << ". Judul: " << current->judul
                 << " | Penyanyi: " << current->penyanyi
                 << " | Genre: " << current->genre
                 << " | Durasi: " << current->durasi << "s"
                 << (current->favorit ? " [FAVORIT]" : "")
                 << endl;
        }
        current = current->next;
    }

    if (count == 0) {
        cout << "Lagu tidak ditemukan.\n";
    }
    tekanEnter();
}


//4 Menu Your Library
void menuYourLibrary(lagu* head_lagu, playlist* &head_playlist) {
    bool ulang = true;
    while (ulang) {
        cout << "\n=== YOUR LIBRARY ===\n";
        cout << "1. Lagu Favorit\n";
        cout << "2. My Playlists\n";
        cout << "0. Kembali ke Main Menu\n";
        cout << "Pilih: ";
        int pilih;
        cin >> pilih;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nInput tidak valid.\n";
            continue;
        }

        if (pilih == 1) {
            cout << "\n-- Lagu Favorit --\n";
            cout << "1. Tampilkan Lagu Favorit\n";
            cout << "2. Edit Favorit (tambah/hapus)\n";
            cout << "0. Kembali\n";
            cout << "Pilih: ";
            int sub;
            cin >> sub;
            if (sub == 1) {
                tampilkanLaguFavorit(head_lagu);
                tekanEnter();
            } else if (sub == 2) {
                int jumlah = hitungJumlahLagu(head_lagu);
                tandaiLaguFavorit(head_lagu, jumlah);
            }
        } else if (pilih == 2) {
            cout << "\n-- My Playlists --\n";
            cout << "1. Lihat playlist\n";
            cout << "2. Bikin new playlist\n";
            cout << "3. Add lagu ke playlist\n";
            cout << "0. Kembali\n";
            cout << "Pilih: ";
            int sub;
            cin >> sub;
            if (sub == 1) {
                lihatIsiPlaylist(head_playlist);
            } else if (sub == 2) {
                tambahPlaylistBaru(head_playlist);
            } else if (sub == 3) {
                tambahLaguKePlaylist(head_lagu, head_playlist);
            }
        } else if (pilih == 0) {
            ulang = false;
        } else {
            cout << "\nPilihan di luar menu.\n";
        }
    }
}

//4 Menu Studio Mode
void menuStudioMode(lagu* &head_lagu, playlist* &head_playlist) {
    bool ulang = true;
    while (ulang) {
        cout << "\n=== STUDIO MODE ===\n";
        cout << "1. Tambah Lagu\n";
        cout << "2. Hapus Lagu\n";
        cout << "3. Edit Data Lagu\n";
        cout << "0. Kembali ke Main Menu\n";
        cout << "Pilih: ";
        int pilih;
        cin >> pilih;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nInput tidak valid.\n";
            continue;
        }

        switch (pilih) {
            case 1:
                menambahkanLagu(head_lagu);
                break;
            case 2:
                menghapuslagu(head_lagu);
                break;
            case 3:
                editlagu(head_lagu);
                break;
            case 0:
                ulang = false;
                break;
            default:
                cout << "\nPilihan di luar menu.\n";
                break;
        }
    }
}

//2
playlist* buatPlaylistBaru(const string &nama) {
    playlist* p = new playlist;     //alokasi memori untuk playlist baru
    p->nama = nama;                //inisialisai field nama dengan parameter yang diberikan
    p->head_lagu = nullptr;       //inisialisasi head_lagu sebagai null (belum ada lagu)
    p->next = nullptr;           //inisialisasi next sebagai null (belum ada playlist berikutnya)
    return p;                    //kembalikan pointer ke playlist baru
}

//2 Fungsi untuk menambahkan playlist baru
void tambahPlaylistBaru(playlist* &head_playlist) {
    cin.ignore();
    cout << "\nMasukkan nama playlist baru: ";
    string nama;                //variabel untuk menyimpan nama playlist
    getline(cin, nama);         //membaca nama playlist dari input user

    //buat playlist baru
    playlist* baru = buatPlaylistBaru(nama);   //panggil fungsi buatPlaylistBaru
    baru->next = head_playlist;               //menghubungkan node baru yang akan menunjuk ke head lama
    head_playlist = baru;                     //mengubah head_playlist untuk menunjuk ke node baru

    cout << "\nPlaylist \"" << nama << "\" berhasil dibuat.\n";
    tekanEnter();
}

//2 Fungsi untuk menampilkan daftar playlist
void tampilkanDaftarPlaylist(playlist* head_playlist) {
    //Cek apakah ada playlist atau tidak
    if (head_playlist == nullptr) {                 
        cout << "\nBelum ada playlist.\n";
        return;
    }
    int i = 1;                   // inisialisasi counter mulai dari 1
    playlist* p = head_playlist;      // pointer untuk traversing 'p' akan bergerak dari node pertama ke node berikutnya

    //iterasi selama pointer tidak mencapai akhir (nullptr)
    while (p != nullptr) {
        cout << i++ << ". " << p->nama << endl;    //tampilkan nomor dan nama playlist
        p = p->next;                              //pindah ke playlist berikutnya
    }
}

//2
playlist* pilihPlaylist(playlist* head_playlist) {
    //Cek apakah ada playlist atau tidak
    if (head_playlist == nullptr) {
        cout << "\nBelum ada playlist.\n";
        return nullptr; //kembalikan null jika tidak ada playlist
    }

    //Tampilkan daftar playlist
    tampilkanDaftarPlaylist(head_playlist);
    cout << "Pilih nomor playlist: ";

    //meminta input dari user
    int pilih;
    cin >> pilih;

    //cek apakah input valid
    if (cin.fail() || pilih < 1) {
        cin.clear();                    //bersihkan errpr flag
        cin.ignore(1000, '\n');         //buang input yang salah
        cout << "\nPilihan tidak valid.\n";
        return nullptr;
    }

    //cari playlist yang dipilih
    int i = 1;                          //inisialisasi counter mulai dari 1
    playlist* p = head_playlist;        //pointer untuk traversing

    //loop sampai menemukan playlist yang dipilih
    while (p != nullptr && i < pilih) {
        p = p->next;        //pindah ke playlist berikutnya
        i++;
    }

    //cek apakah playlist ditemukan
    if (p == nullptr) {
        cout << "\nPlaylist tidak ditemukan.\n";
    }
    return p;               //kembalikan pointer ke playlist yang dipilih
}

//2 Fungsi untuk melihat isi playlist
void lihatIsiPlaylist(playlist* head_playlist) {
    // Pilih playlist yang ingin dilihat
    playlist* p = pilihPlaylist(head_playlist);
    if (p == nullptr) {
        tekanEnter();
        return;
    }

    //sort lagu dalam playlist
    sort_lagu(head_playlist);

    // Tampilkan isi playlist
    cout << "\nIsi playlist \"" << p->nama << "\":\n";
    tampilanLagu(p->head_lagu);               //p->head-lagu = pointer ke lagu pertama
    tekanEnter();                             //tekan enter untuk kembali
}

//1 fungsi menambahkan lagu ke awal linked list 
void tambahLaguKeList(lagu* &head_lagu,
                      const string &judul,
                      const string &penyanyi,
                      const string &genre,
                      int durasi,
                      bool favorit) {
    lagu* baru = buatLaguBaru(judul, penyanyi, genre, durasi, favorit);
    baru->next = head_lagu;
    head_lagu = baru;
}

//1 membuat data base lagu awal yang telah disediaka dan menyimpannya kedalam LaguDB.txt
void buatDatabaseDefault(const string &namaFile) {
    ofstream f(namaFile.c_str());//membuka file
    if (!f.is_open()) return;
    //proses mengisi file
    f << "Sorai|Nadin Amizah|Lainnya|278|0\n";
    f << "Rumpang|Nadin Amizah|Lainnya|258|0\n";
    f << "Paman Tua|Nadin Amizah|Lainnya|225|0\n";
    f << "Rayuan Perempuan Gila|Nadin Amizah|Lainnya|320|0\n";
    f << "Is It The Answer?|Reality Club|Lainnya|225|0\n";
    f << "Elastic Hearts|Reality Club|Lainnya|250|0\n";
    f << "Anything You Want|Reality Club|Lainnya|217|0\n";
    f << "Telenovela|Reality Club|Lainnya|225|0\n";
    f << "Alexandra|Reality Club|Lainnya|205|0\n";
    f << "Secukupnya|Hindia|Lainnya|208|0\n";
    f << "Evaluasi|Hindia|Lainnya|200|0\n";
    f << "Cincin|Hindia|Lainnya|266|0\n";
    f << "Jam Makan Siang|Hindia|Lainnya|254|0\n";
    f << "Membasuh|Hindia|Lainnya|370|0\n";
    f << "Into You|Ariana Grande|Pop|244|0\n";
    f << "we can’t be friends|Ariana Grande|Pop|228|0\n";
    f << "7 rings|Ariana Grande|Pop|178|0\n";
    f << "yes, and?|Ariana Grande|Pop|214|0\n";
    f << "pov|Ariana Grande|Pop|201|0\n";
    f << "Up|Cardi B|Lainnya|156|0\n";
    f << "Money|Cardi B|Lainnya|183|0\n";
    f << "Bodak Yellow|Cardi B|Lainnya|223|0\n";
    f << "WAP|Cardi B|Lainnya|187|0\n";
    f << "Hot Sh*t|Cardi B|Lainnya|210|0\n";
    f << "Fly Me to the Moon|Frank Sinatra|Jazz|147|0\n";
    f << "What a Wonderful World|Louis Armstrong|Jazz|141|0\n";
    f << "The Girl from Ipanema|Stan Getz|Jazz|315|0\n";
    f << "L-O-V-E|Nat King Cole|Jazz|153|0\n";
    f << "My Funny Valentine|Chet Baker|Jazz|139|0\n";
    f << "At Last|Etta James|Jazz|180|0\n";
    f << "Sial|Mahalini|Pop|243|0\n";
    f << "Just the Way You Are|Bruno Mars|Pop|220|0\n";
    f << "drivers license|Olivia Rodrigo|Pop|242|0\n";
    f << "Levitating|Dua Lipa|Pop|203|0\n";
    f << "Kangen|Dewa 19|Rock|309|0\n";
    f << "Do I Wanna Know?|Arctic Monkeys|Rock|272|0\n";
    f << "Numb|Linkin Park|Rock|187|0\n";
    f << "Sweet Child O' Mine|Guns N' Roses|Rock|356|0\n";
    f << "Bitterlove|Ardhito Pramono|Jazz|250|0\n";
    f << "From The Start|Laufey|Jazz|169|0\n";
    f << "Feeling Good|Michael Buble|Jazz|237|0\n";
    f << "Don't Know Why|Norah Jones|Jazz|186|0\n";
    f << "Fur Elise|L. van Beethoven|Classical|175|0\n";
    f << "Turkish March|Mozart|Classical|211|0\n";
    f << "Nocturne Op. 9 No. 2|Chopin|Classical|272|0\n";
    f << "Cello Suite No. 1|Johann S. Bach|Classical|150|0\n";
    f << "Gala Bunga Matahari|Sal Priadi|Lainnya|203|0\n";
    f << "Lose Yourself|Eminem|Lainnya|326|0\n";
    f << "Akad|Payung Teduh|Lainnya|260|0\n";
    f << "Lantas|Juicy Luicy|Lainnya|228|0\n";

    f.close();//tutup file
}


//1 Load databaseplaylist yang berada pada playlist.txt
void loadDatabasePlaylist(playlist* &head_playlist, const string &namaFile) {
    ifstream f(namaFile.c_str());//membuka file playlist.txt
    if (!f.is_open()) {
        cout << "[DEBUG] Gagal membuka file: " << namaFile << " (Pastikan file ada di folder yang sama dengan .exe)\n";
        return;
    }

    string line;
    playlist* current_playlist = nullptr;
    
    while (getline(f, line)) { //mulai membaca file
        
        size_t foundPos = line.find("PLAYLIST:"); // mencari kata Playlist
        
        if (foundPos != string::npos) {//Memasukkan Playlist pertama
            string nama_playlist_raw = line.substr(foundPos + 9); 
            size_t first_char = nama_playlist_raw.find_first_not_of(" \t\n\r");
            if (first_char == string::npos) continue; 
            
            size_t last_char = nama_playlist_raw.find_last_not_of(" \t\n\r");
            string nama_playlist = nama_playlist_raw.substr(first_char, (last_char - first_char + 1));

            playlist* baru = buatPlaylistBaru(nama_playlist);
            baru->next = head_playlist;
            head_playlist = baru;
            current_playlist = head_playlist;    

        } else if (line.find("ENDPLAYLIST") != string::npos) {//jika lagu pada Playlist selesai
            current_playlist = nullptr;    
            
        } else if (current_playlist != nullptr) {
            size_t pos1 = line.find('|');
            size_t pos2 = line.find('|', pos1 + 1);
            size_t pos3 = line.find('|', pos2 + 1);
            size_t pos4 = line.find('|', pos3 + 1);

            if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos && pos4 != string::npos) {
                string judul = line.substr(0, pos1);
                string penyanyi = line.substr(pos1 + 1, pos2 - pos1 - 1);
                string genre = line.substr(pos2 + 1, pos3 - pos2 - 1);
                string durasiStr = line.substr(pos3 + 1, pos4 - pos3 - 1);
                string favStr = line.substr(pos4 + 1);
                

                int durasi = atoi(durasiStr.c_str());
                int favFlag = atoi(favStr.c_str());
                bool favorit = (favFlag != 0);

                if (judul != "") {
                    lagu* laguBaru = buatLaguBaru(judul, penyanyi, genre, durasi, favorit);
                    laguBaru->next = current_playlist->head_lagu;
                    current_playlist->head_lagu = laguBaru;
                }
            }
        }
    }
    f.close();
}


//1 fungsi untuk menyimpan lagu ke dalam file txt
void simpanDatabaseLagu(lagu* head_lagu, const string &namaFile) {
    ofstream f(namaFile.c_str());//membuka file
    if (!f.is_open()) return;
    lagu* p = head_lagu;
    //proses pengisian file
    while (p != nullptr) {
        f << p->judul << "|" << p->penyanyi << "|" << p->genre << "|" << p->durasi << "|" << (p->favorit ? 1 : 0) << "\n";
        p = p->next;
    }
    f.close();//menutup file
}


//1 fungsi untuk menyimpan lagu ke dalam file txt
void simpanLaguFavorit(lagu* head_lagu, const string &namaFile) {
    ofstream f(namaFile.c_str());//membuka file
    if (!f.is_open()) return;
    lagu* p = head_lagu;
    //proses pengisian file
    while (p != nullptr) {
        if (p->favorit) {
            f << p->judul << "|" << p->penyanyi << "|" << p->genre << "|" << p->durasi << "\n";
        }
        p = p->next;
    }
    f.close();//menutup file
}

//1 fungsi untuk menyimpan playlist kedalam file txt
void simpanSemuaPlaylist(playlist* head_playlist, const string &namaFile) {
    ofstream f(namaFile.c_str());//membuka file
    if (!f.is_open()) return;
    playlist* p = head_playlist;
    //proses pengisian file
    while (p != nullptr) {
        f << "PLAYLIST:" << p->nama << "\n";
        lagu* l = p->head_lagu;
        while (l != nullptr) {
            f << l->judul << "|" << l->penyanyi << "|" << l->genre << "|" << l->durasi << "|" << (l->favorit ? 1 : 0) << "\n";
            l = l->next;
        }
        f << "ENDPLAYLIST\n";
        p = p->next;
    }
    f.close();//menutup file
}


//1 Load semua playlist dari file ke linked list
void loadSemuaPlaylist(playlist* &head_playlist, const string &namaFile) {
    ifstream f(namaFile.c_str());
    if (!f.is_open()) {
        cout << "[INFO] File Playlist.txt belum ada, dimulai dengan playlist kosong.\n";
        return;
    }

    string line;
    while (getline(f, line)) {
        if (line.substr(0, 9) == "PLAYLIST:") {
            // Baca nama playlist
            string namaPlaylist = line.substr(9);
            
            // Buat playlist baru
            playlist* newPlaylist = new playlist;
            newPlaylist->nama = namaPlaylist;
            newPlaylist->head_lagu = nullptr;
            newPlaylist->next = head_playlist;
            head_playlist = newPlaylist;
            
            // Baca lagu-lagu dalam playlist
            while (getline(f, line)) {
                if (line == "ENDPLAYLIST") break;
                
                // Parse lagu dari format: judul|penyanyi|genre|durasi|favorit
                size_t pos1 = line.find('|');
                size_t pos2 = line.find('|', pos1 + 1);
                size_t pos3 = line.find('|', pos2 + 1);
                size_t pos4 = line.find('|', pos3 + 1);
                
                if (pos1 != string::npos && pos2 != string::npos && 
                    pos3 != string::npos && pos4 != string::npos) { 
                    
                    //kalo ditemukan masuk sini
                    string judul = line.substr(0, pos1);
                    string penyanyi = line.substr(pos1 + 1, pos2 - pos1 - 1);
                    string genre = line.substr(pos2 + 1, pos3 - pos2 - 1);
                    int durasi = atoi(line.substr(pos3 + 1, pos4 - pos3 - 1).c_str()); //atoi ubah string jadi int
                    bool favorit = atoi(line.substr(pos4 + 1).c_str()) != 0;
                    
                    // Tambah lagu ke playlist
                    lagu* lagoBaru = new lagu;
                    lagoBaru->judul = judul;
                    lagoBaru->penyanyi = penyanyi;
                    lagoBaru->genre = genre;
                    lagoBaru->durasi = durasi;
                    lagoBaru->favorit = favorit;
                    lagoBaru->next = newPlaylist->head_lagu;
                    newPlaylist->head_lagu = lagoBaru;
                }
            }
        }
    }

    f.close();
    cout << "[INFO] Playlist berhasil dimuat dari file.\n";
}

//1 fungsi untuk memuat lagu dari file ke linked list
void loadDatabaseLagu(lagu* &head_lagu, const string &namaFile) {
    ifstream f(namaFile.c_str());
    if (!f.is_open()) {
        buatDatabaseDefault(namaFile);
        f.open(namaFile.c_str());
        if (!f.is_open()) return;
    }

    while (!f.eof()) {
        string judul, penyanyi, genre;
        string durasiStr, favStr;

        if (!getline(f, judul, '|')) break;
        if (!getline(f, penyanyi, '|')) break;
        if (!getline(f, genre, '|')) break;
        if (!getline(f, durasiStr, '|')) break;
        if (!getline(f, favStr)) break;

        if (judul == "") continue;

        int durasi = atoi(durasiStr.c_str());
        int favFlag = atoi(favStr.c_str());
        bool favorit = (favFlag != 0);

        tambahLaguKeList(head_lagu, judul, penyanyi, genre, durasi, favorit);
    }

    f.close();
}

//1 fungsi untuk menambahkan lagu ke playlist
void tambahLaguKePlaylist(lagu* head_lagu, playlist* head_playlist) {
    if (head_lagu == nullptr) {
        cout << "\nDatabase lagu masih kosong. Tambah lagu dulu di Studio Mode.\n";
        tekanEnter();
        return;
    }
    playlist* p = pilihPlaylist(head_playlist);
    if (p == nullptr) {
        tekanEnter();
        return;
    }

    cin.ignore();
    cout << "\nMasukkan judul lagu yang ingin dimasukkan ke playlist: ";
    string judul;
    getline(cin, judul);

    lagu* sumber = carilagu(head_lagu, judul);
    if (sumber == nullptr) {
        cout << "\nLagu tidak ada di database.\n";
        tekanEnter();
        return;
    }

    lagu* copy = buatLaguBaru(sumber->judul, sumber->penyanyi, sumber->genre, sumber->durasi, sumber->favorit);
    copy->next = p->head_lagu;
    p->head_lagu = copy;

    cout << "\nLagu \"" << judul << "\" berhasil ditambahkan ke playlist \"" << p->nama << "\".\n";
    tekanEnter();
}

//4 MAIN
int main() {
    lagu* head_lagu = nullptr; //pointer ke lagu pertama null
    playlist* head_playlist = nullptr; //pointer ke playlist pertama null
    loadDatabaseLagu(head_lagu, "LaguDB.txt"); //memuat database lagu dari file
    loadSemuaPlaylist(head_playlist, "Playlist.txt"); //memuat playlist dari file

    bool jalan = true; //loop utama, true=terus berjalan
    while (jalan) { //dirun 
        cout << "\n";
        cout << " __     ______   ______  \n";
        cout << "/\\ \\   /\\__  _\\ /\\  ___\\   \n";
        cout << "\\ \\ \\  \\/_/\\ \\/ \\ \\___  \\      \n";
        cout << " \\ \\_\\    \\ \\_\\  \\/\\_____\\     \n";
        cout << "  \\/_/     \\/_/   \\/_____/       \n";
        cout << "\n       IT'S SPOTIFY KW             \n";
        cout << "\\//\\//\\//\\//\\//\\//\\//\\//\\//\\\\\n";

        cout << " ___________________\n";
        cout << "((                  ))\n";
        cout << " ))    MAIN MENU   (( \n";
        cout << "((                  ))\n";
        cout << " --------------------\n";
        cout << "| 1. Discover (Jelajahi&Cari Lagu)\n";
        cout << "| 2. Your Library (Playlist&Favorit)\n";
        cout << "| 3. Studio Mode (Tambah/Hapus Lagu&Simpan)\n";
        cout << "| 4. Save&Exit\n";
        cout << "---------------------------------------------\n";
        cout << "Enter pilihanmu kids (1/2/3/4): ";

        int pilih; 
        cin >> pilih;

        if (cin.fail()) { //bukan angka
            cin.clear(); //bersihin rror
            cin.ignore(1000, '\n'); //sampai ketemu enter
            cout << "\nInput tidak valid. Masukkan angka 1-4.\n";
            continue; //ulang ke menu utama, skip
        }

        switch (pilih) { //menu pilihan
            case 1:
                menuDiscover(head_lagu, head_playlist); //panggil fungsi, pointer head lagu dan playlist agar bisa diakses linked listnya
                break;
            case 2:
                menuYourLibrary(head_lagu, head_playlist);
                break;
            case 3:
                menuStudioMode(head_lagu, head_playlist);
                break;
            case 4: //save & exit
                simpanDatabaseLagu(head_lagu, "LaguDB.txt"); //list ditunjuk head_lagu disimpen
                simpanLaguFavorit(head_lagu, "Favorit.txt"); 
                simpanSemuaPlaylist(head_playlist, "Playlist.txt");
                cout << "\nData disimpan. Terima kasih sudah memakai IT'S SPOTIFY KW.\n";
                jalan = false; //keluar dari loop
                break;
            default:
                cout << "\nPilihan di luar menu, silakan ulangi.\n";
                break;
        }
    }

    return 0;
}
