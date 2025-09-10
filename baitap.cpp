#include <iostream>
#include <string>
using namespace std;


class SinhVien {
protected:
    string maSV;
    float toan, ly, hoa;
public:
    SinhVien(string ma = "", float t = 0, float l = 0, float h = 0) {
        maSV = ma; toan = t; ly = l; hoa = h;
    }
    ~SinhVien() {}

    friend istream& operator>>(istream& is, SinhVien& sv) {
        cout << "Nhap ma sinh vien: "; is >> sv.maSV;
        cout << "Nhap diem Toan: "; is >> sv.toan;
        cout << "Nhap diem Ly: "; is >> sv.ly;
        cout << "Nhap diem Hoa: "; is >> sv.hoa;
        return is;
    }

    friend ostream& operator<<(ostream& os, const SinhVien& sv) {
        os << "Ma SV: " << sv.maSV 
           << " | Toan: " << sv.toan
           << " | Ly: " << sv.ly
           << " | Hoa: " << sv.hoa;
        return os;
    }

    float getToan() const { return toan; }
    float getLy() const { return ly; }
    float getHoa() const { return hoa; }
};


class GDQP {
protected:
    float gdqp;
public:
    GDQP(float g = 0) { gdqp = g; }
    ~GDQP() {}

    friend istream& operator>>(istream& is, GDQP& g) {
        cout << "Nhap diem GDQP: "; is >> g.gdqp;
        return is;
    }

    friend ostream& operator<<(ostream& os, const GDQP& g) {
        os << " | GDQP: " << g.gdqp;
        return os;
    }

    float getGDQP() const { return gdqp; }
};


class TinhDiem : public SinhVien, public GDQP {
public:
    TinhDiem(string ma = "", float t = 0, float l = 0, float h = 0, float g = 0)
        : SinhVien(ma, t, l, h), GDQP(g) {}

    float tinhTong() const {
        return getToan() + getLy() + getHoa() + getGDQP();
    }

    float tinhTrungBinh() const {
        return tinhTong() / 4.0;
    }

    friend istream& operator>>(istream& is, TinhDiem& td) {
        is >> (SinhVien&)td;   
        is >> (GDQP&)td;       
        return is;
    }

    friend ostream& operator<<(ostream& os, const TinhDiem& td) {
        os << (SinhVien&)td;
        os << (GDQP&)td;
        os << " | Tong diem: " << td.tinhTong()
           << " | Diem TB: " << td.tinhTrungBinh();
        return os;
    }
};


int main() {
    TinhDiem sv[3];

    cout << "=== NHAP THONG TIN 3 SINH VIEN ===" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "\nSinh vien thu " << i+1 << ":" << endl;
        cin >> sv[i];
    }

    cout << "\n=== DANH SACH SINH VIEN ===" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "\nSinh vien " << i+1 << ": " << sv[i] << endl;
    }

    return 0;
}
