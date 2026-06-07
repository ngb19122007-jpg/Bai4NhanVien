#ifndef NHANVIEN_H
#define NHANVIEN_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ==================== LỚP CHA: NHAN VIEN ====================
class NhanVien {
protected:
    string maNV;
    string hoTen;
    int tuoi;
    string sdt;
    string email;
    long long luongCoBan;

public:
    NhanVien();
    virtual ~NhanVien(); // Destructor ảo để giải phóng vùng nhớ an toàn

    virtual void nhap();
    virtual void xuat() const;
    virtual long long tinhLuong() const = 0; // Hàm thuần ảo (Pure virtual function)

    // Getter để phục vụ các yêu cầu thống kê ở hàm main
    string getMaNV() const;
    string getHoTen() const;
    long long getLuong() const { return tinhLuong(); }
};

// ==================== LỚP CON: LẬP TRÌNH VIÊN ====================
class LapTrinhVien : public NhanVien {
private:
    int soGioOvertime;

public:
    LapTrinhVien();
    void nhap() override;
    void xuat() const override;
    long long tinhLuong() const override;
};

// ==================== LỚP CON: KIỂM CHỨNG VIÊN ====================
class KiemChungVien : public NhanVien {
private:
    int soLoiPhatHien;

public:
    KiemChungVien();
    void nhap() override;
    void xuat() const override;
    long long tinhLuong() const override;
};

// ==================== LỚP QUẢN LÝ DANH SÁCH ====================
class CongTy {
private:
    vector<NhanVien*> dsNhanVien; // Sử dụng con trỏ lớp cha để đạt tính Đa hình

public:
    ~CongTy(); // Cần giải phóng vùng nhớ của các con trỏ khi hủy đối tượng

    void nhapDanhSach();                         // Yêu cầu a
    void xuatDanhSach() const;                   // Yêu cầu b
    double tinhLuongTrungBinh() const;
    void xuatNVLuongThapHonTrungBinh() const;    // Yêu cầu c
    void xuatNVLuongCaoNhat() const;             // Yêu cầu d
    void xuatNVLuongThapNhat() const;            // Yêu cầu e
    void xuatLTVLuongCaoNhat() const;            // Yêu cầu f
    void xuatKCVLuongThapNhat() const;           // Yêu cầu g
};

#endif
