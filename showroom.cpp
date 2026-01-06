#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

struct Mobil{ string kode, merk, model; int tahun; long long harga; bool tersedia=true; };

void flushIn(){ cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }

template<class T>
bool inNum(const string& p, T& x){
    cout<<p;
    if(cin>>x) return true;
    cout<<"Input harus angka!\n"; flushIn(); return false;
}

int idx(const vector<Mobil>& d, const string& k){
    for(int i=0;i<(int)d.size();++i) if(d[i].kode==k) return i;
    return -1;
}

void tampil(const vector<Mobil>& d){
    if(d.empty()){ cout<<"Data kosong!\n"; return; }
    cout<<left<<setw(8)<<"KODE"<<setw(12)<<"MERK"<<setw(12)<<"MODEL"<<setw(6)<<"THN"
        <<setw(12)<<"HARGA"<<setw(10)<<"STATUS"<<"\n"<<string(60,'-')<<"\n";
    for(auto &m:d)
        cout<<left<<setw(8)<<m.kode<<setw(12)<<m.merk<<setw(12)<<m.model<<setw(6)<<m.tahun
            <<setw(12)<<m.harga<<setw(10)<<(m.tersedia?"Ada":"Jual")<<"\n";
}

int main(){
    vector<Mobil> d; int p;
    while(true){
        cout<<"\n=== SHOWROOM MOBIL ===\n"
              "1 Tambah\n2 Tampil\n3 Cari\n4 Ubah\n5 Hapus\n6 Jual\n7 Laporan\n8 Sort\n0 Keluar\n";
        if(!inNum("Pilih: ", p)) continue;
        if(p==0) break;

        if(p==1){
            Mobil m;
            cout<<"Kode : "; cin>>m.kode;
            if(idx(d,m.kode)!=-1){ cout<<"Kode sudah ada!\n"; continue; }
            cout<<"Merk : "; cin>>m.merk;
            cout<<"Model: "; cin>>m.model;
            if(!inNum("Tahun: ", m.tahun) || !inNum("Harga: ", m.harga)) continue;
            d.push_back(m); cout<<"Berhasil tambah.\n";
        }
        else if(p==2) tampil(d);
        else if(p==3){
            string k; cout<<"Masukkan kode: "; cin>>k;
            int i=idx(d,k);
            if(i==-1) cout<<"Tidak ditemukan.\n";
            else{
                auto &m=d[i];
                cout<<"Ditemukan: "<<m.kode<<" "<<m.merk<<" "<<m.model<<" "<<m.tahun<<" "<<m.harga
                    <<" "<<(m.tersedia?"Ada":"Jual")<<"\n";
            }
        }
        else if(p==4){
            string k; cout<<"Kode yang diubah: "; cin>>k;
            int i=idx(d,k);
            if(i==-1) cout<<"Tidak ditemukan.\n";
            else{
                auto &m=d[i];
                cout<<"Merk baru : "; cin>>m.merk;
                cout<<"Model baru: "; cin>>m.model;
                if(!inNum("Tahun baru: ", m.tahun) || !inNum("Harga baru: ", m.harga)) continue;
                cout<<"Berhasil ubah.\n";
            }
        }
        else if(p==5){
            string k; cout<<"Kode yang dihapus: "; cin>>k;
            int i=idx(d,k);
            if(i==-1) cout<<"Tidak ditemukan.\n";
            else{ d.erase(d.begin()+i); cout<<"Berhasil hapus.\n"; }
        }
        else if(p==6){
            string k; cout<<"Kode yang dijual: "; cin>>k;
            int i=idx(d,k);
            if(i==-1) cout<<"Tidak ditemukan.\n";
            else if(!d[i].tersedia) cout<<"Sudah terjual.\n";
            else{ d[i].tersedia=false; cout<<"Berhasil dijual.\n"; }
        }
        else if(p==7){
            int ada=0,jual=0; for(auto &m:d) (m.tersedia?ada:jual)++;
            cout<<"Total: "<<d.size()<<"\nTersedia: "<<ada<<"\nTerjual: "<<jual<<"\n";
        }
        else if(p==8){
            int by; if(!inNum("Sort 1=Harga 2=Tahun: ", by)) continue;
            if(by==1) sort(d.begin(), d.end(), [](auto&a, auto&b){ return a.harga<b.harga; });
            else if(by==2) sort(d.begin(), d.end(), [](auto&a, auto&b){ return a.tahun<b.tahun; });
            else{ cout<<"Pilihan sort salah.\n"; continue; }
            cout<<"Sorting selesai.\n";
        }
        else cout<<"Pilihan salah.\n";
    }
    cout<<"Program selesai.\n";
}
