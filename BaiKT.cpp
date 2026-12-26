// Họ tên: Đỗ Trung Kiên    MSSV: 2071020107    Lớp: CNTT 20-02
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
using namespace std;

int main() {
    const double GIO_MAX = 84, IT_DUNG = 10;
    const int LOI_MAX = 50;
    string mssv;
    bool hopLe;
    do {
        cout << "Nhap MSSV: ";
        if (!getline(cin, mssv)) return 1;
        hopLe = mssv.size() >= 3;
        for (char c : mssv)
            if (c < '0' || c > '9') hopLe = false;
        if (!hopLe) cout << "MSSV khong hop le\n";
    } while (!hopLe);

    // Tinh nguong theo ba chu so cuoi
    const size_t n = mssv.size();
    int S = (mssv[n-3]-'0')*100 + (mssv[n-2]-'0')*10 + mssv[n-1]-'0';
    int H = 30 + S % 31, K = 3 + S % 4;
    cout << "MSSV: " << mssv << "\nS = " << S
         << "\nH = " << H << "\nK = " << K << '\n';

    ifstream fin("sudung.txt");
    if (!fin) {
        cout << "Khong mo duoc sudung.txt\n";
        return 1;
    }
    ofstream fout("ketqua.txt");
    if (!fout) {
        cout << "Khong mo duoc ketqua.txt\n";
        return 1;
    }
    fout << "MSSV: " << mssv << "\nH = " << H << "\nK = " << K << '\n';

    int dung = 0, sai = 0, tongLoi = 0;
    int baoTri = 0, taiCao = 0, itDung = 0, binhThuong = 0;
    double tongGio = 0, lon = 0, nho = 0;
    string mayLon, mayNho, dong;
    while (getline(fin, dong)) {
        stringstream ss(dong);
        string ma, a, b, thua, trangThai;
        if (!(ss >> ma)) continue;
        // Tach rieng hai truong de phat hien sai kieu
        ss >> a >> b;
        stringstream docGio(a), docLoi(b);
        double gio;
        int loi;
        if (!(docGio >> gio) || !docGio.eof() ||
            !(docLoi >> loi) || !docLoi.eof() || (ss >> thua) ||
            gio < 0 || gio > GIO_MAX || loi < 0 || loi > LOI_MAX) {
            fout << ma << " LOI\n";
            sai++;
            continue;
        }

        // Uu tien bao tri truoc tai cao
        if (loi >= K) {
            trangThai = "Can bao tri";
            baoTri++;
        } else if (gio >= H) {
            trangThai = "Tai cao";
            taiCao++;
        } else if (gio < IT_DUNG) {
            trangThai = "It dung";
            itDung++;
        } else {
            trangThai = "Binh thuong";
            binhThuong++;
        }
        if (dung == 0 || gio > lon) {
            lon = gio;
            mayLon = ma;
        }
        if (dung == 0 || gio < nho) {
            nho = gio;
            mayNho = ma;
        }
        dung++;
        tongGio += gio;
        tongLoi += loi;
        fout << fixed << setprecision(1) << ma << " " << gio
             << " " << gio / GIO_MAX * 100 << "% " << trangThai << '\n';
    }

    // Dung chung noi dung thong ke cho man hinh va tep
    ostringstream kq;
    kq << "So dong hop le: " << dung << "\nSo dong loi: " << sai << '\n';
    kq << fixed << setprecision(2) << "Tong gio: " << tongGio << '\n';
    if (dung == 0) {
        kq << "Khong co du lieu hop le\n";
    } else {
        kq << "Trung binh gio: " << tongGio / dung << '\n';
        kq << "May dung nhieu nhat: " << mayLon << '\n';
        kq << "May dung it nhat: " << mayNho << '\n';
    }
    kq << "Tong so lan bao loi: " << tongLoi << '\n';
    kq << "Can bao tri: " << baoTri << "\nTai cao: " << taiCao
       << "\nIt dung: " << itDung << "\nBinh thuong: " << binhThuong << '\n';
    cout << kq.str();
    fout << kq.str();
    return 0;
}
