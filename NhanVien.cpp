#include "NhanVien.h"
#include <iomanip>

// ==================== CÀI ĐẶT LỚP NHAN VIEN ====================
NhanVien::NhanVien() : maNV(""), hoTen(""), tuoi(0), sdt(""), email(""), luongCoBan(0) {}
NhanVien::~NhanVien() {}

void NhanVien::nhap() {
    cout << "Nhap ma nhan vien: ";
    getline(cin, maNV);
    cout << "Nhap ho ten: ";
    getline(cin, hoTen);
    cout << "Nhap tuoi: ";
    cin >> tuoi;
    cin.ignore();
    cout << "Nhap so dien thoai: ";
    getline(cin, sdt);
    cout << "Nhap email: ";
    getline(cin, email);
    cout << "Nhap luong co ban: ";
    cin >> luongCoBan;
}

void NhanVien::xuat() const {
    cout << "Ma: " << maNV << " | Ten: " << hoTen << " | Tuoi: " << tuoi
         << " | SDT: " << sdt << " | Email: " << email
         << " | Luong CB: " << luongCoBan;
}

string NhanVien::getMaNV() const { return maNV; }
string NhanVien::getHoTen() const { return hoTen; }


// ==================== CÀI ĐẶT LỚP LẬP TRÌNH VIÊN ====================
LapTrinhVien::LapTrinhVien() : NhanVien(), soGioOvertime(0) {}

void LapTrinhVien::nhap() {
    NhanVien::nhap(); // Gọi lại hàm nhập của lớp cha
    cout << "Nhap so gio overtime: ";
    cin >> soGioOvertime;
    cin.ignore();
}

void LapTrinhVien::xuat() const {
    NhanVien::xuat(); // Gọi lại hàm xuất của lớp cha
    cout << " | Overtime: " << soGioOvertime << " gio"
         << " | -> TONG LUONG: " << tinhLuong() << " VND" << endl;
}

long long LapTrinhVien::tinhLuong() const {
    return luongCoBan + (soGioOvertime * 200000LL);
}


// ==================== CÀI ĐẶT LỚP KIỂM CHỨNG VIÊN ====================
KiemChungVien::KiemChungVien() : NhanVien(), soLoiPhatHien(0) {}

void KiemChungVien::nhap() {
    NhanVien::nhap(); // Gọi lại hàm nhập của lớp cha
    cout << "Nhap so loi phat hien: ";
    cin >> soLoiPhatHien;
    cin.ignore();
}

void KiemChungVien::xuat() const {
    NhanVien::xuat(); // Gọi lại hàm xuất của lớp cha
    cout << " | So loi: " << soLoiPhatHien
         << " | -> TONG LUONG: " << tinhLuong() << " VND" << endl;
}

long long KiemChungVien::tinhLuong() const {
    return luongCoBan + (soLoiPhatHien * 50000LL);
}


// ==================== CÀI ĐẶT LỚP CONG TY ====================
CongTy::~CongTy() {
    for (NhanVien* nv : dsNhanVien) {
        delete nv; // Giải phóng bộ nhớ động từng phần tử
    }
    dsNhanVien.clear();
}

// a. Nhập vào danh sách nhân viên
void CongTy::nhapDanhSach() {
    int n;
    cout << "Nhap so luong nhan vien can them: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhap thong tin nhan vien thu " << i + 1 << " ---\n";
        cout << "Chon loai nhan vien (1: Lap trinh vien, 2: Kiem chung vien): ";
        int chon;
        cin >> chon;
        cin.ignore();

        NhanVien* nv = nullptr;
        if (chon == 1) {
            nv = new LapTrinhVien();
        } else if (chon == 2) {
            nv = new KiemChungVien();
        } else {
            cout << "Lua chon khong hop le! Bo qua nhan vien nay.\n";
            continue;
        }

        nv->nhap();
        dsNhanVien.push_back(nv);
    }
}

// b. Xuất danh sách nhân viên
void CongTy::xuatDanhSach() const {
    if (dsNhanVien.empty()) {
        cout << "Danh sach nhan vien trong!\n";
        return;
    }
    for (const auto& nv : dsNhanVien) {
        nv->xuat();
    }
}

// Hàm bổ trợ tính lương trung bình
double CongTy::tinhLuongTrungBinh() const {
    if (dsNhanVien.empty()) return 0;
    long long tong = 0;
    for (const auto& nv : dsNhanVien) {
        tong += nv->getLuong();
    }
    return (double)tong / dsNhanVien.size();
}

// c. Xuất danh sách các nhân viên có lương thấp hơn mức lương trung bình
void CongTy::xuatNVLuongThapHonTrungBinh() const {
    double luongTB = tinhLuongTrungBinh();
    cout << "Luong trung binh cua cong ty: " << fixed << setprecision(0) << luongTB << " VND\n";
    cout << "Danh sach nhan vien co luong thap hon trung binh:\n";
    bool timThay = false;
    for (const auto& nv : dsNhanVien) {
        if (nv->getLuong() < luongTB) {
            nv->xuat();
            timThay = true;
        }
    }
    if (!timThay) cout << "Khong co nhan vien nao.\n";
}

// d. Xuất thông tin nhân viên có lương cao nhất
void CongTy::xuatNVLuongCaoNhat() const {
    if (dsNhanVien.empty()) return;
    NhanVien* maxNV = dsNhanVien[0];
    for (size_t i = 1; i < dsNhanVien.size(); i++) {
        if (dsNhanVien[i]->getLuong() > maxNV->getLuong()) {
            maxNV = dsNhanVien[i];
        }
    }
    cout << "Nhan vien co luong cao nhat cong ty:\n";
    maxNV->xuat();
}

// e. Xuất thông tin nhân viên có lương thấp nhất
void CongTy::xuatNVLuongThapNhat() const {
    if (dsNhanVien.empty()) return;
    NhanVien* minNV = dsNhanVien[0];
    for (size_t i = 1; i < dsNhanVien.size(); i++) {
        if (dsNhanVien[i]->getLuong() < minNV->getLuong()) {
            minNV = dsNhanVien[i];
        }
    }
    cout << "Nhan vien co luong thap nhat cong ty:\n";
    minNV->xuat();
}

// f. Xuất thông tin lập trình viên có lương cao nhất
void CongTy::xuatLTVLuongCaoNhat() const {
    LapTrinhVien* maxLTV = nullptr;
    for (const auto& nv : dsNhanVien) {
        // dynamic_cast dung de kiem tra xem con tro nv co thuc su tro toi doi tuong LapTrinhVien khong
        LapTrinhVien* ltv = dynamic_cast<LapTrinhVien*>(nv);
        if (ltv != nullptr) {
            if (maxLTV == nullptr || ltv->getLuong() > maxLTV->getLuong()) {
                maxLTV = ltv;
            }
        }
    }
    if (maxLTV != nullptr) {
        cout << "Lap trinh vien co luong cao nhat:\n";
        maxLTV->xuat();
    } else {
        cout << "Khong co lap trinh vien nao trong danh sach.\n";
    }
}

// g. Xuất thông tin kiểm chứng viên có lương thấp nhất
void CongTy::xuatKCVLuongThapNhat() const {
    KiemChungVien* minKCV = nullptr;
    for (const auto& nv : dsNhanVien) {
        KiemChungVien* kcv = dynamic_cast<KiemChungVien*>(nv);
        if (kcv != nullptr) {
            if (minKCV == nullptr || kcv->getLuong() < minKCV->getLuong()) {
                minKCV = kcv;
            }
        }
    }
    if (minKCV != nullptr) {
        cout << "Kiem chung vien co luong thap nhat:\n";
        minKCV->xuat();
    } else {
        cout << "Khong co kiem chung vien nao trong danh sach.\n";
    }
}
