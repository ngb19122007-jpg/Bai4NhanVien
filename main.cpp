#include "NhanVien.h"

int main() {
    CongTy hoanCau;

    // a. Nhập vào danh sách nhân viên
    cout << "YEU CAU A: NHAP DANH SACH\n";
    hoanCau.nhapDanhSach();

    // b. Xuất danh sách nhân viên
    cout << "\nYEU CAU B: XUAT DANH SACH\n";
    hoanCau.xuatDanhSach();

    // c. Xuất danh sách nhân viên có lương thấp hơn mức trung bình
    cout << "\nYEU CAU C: LUONG THAP HON TRUNG BINH\n";
    hoanCau.xuatNVLuongThapHonTrungBinh();

    // d. Xuất thông tin nhân viên có lương cao nhất
    cout << "\nYEU CAU D: NHAN VIEN LUONG CAO NHAT\n";
    hoanCau.xuatNVLuongCaoNhat();

    // e. Xuất thông tin nhân viên có lương thấp nhất
    cout << "\nYEU CAU E: NHAN VIEN LUONG THAP NHAT\n";
    hoanCau.xuatNVLuongThapNhat();

    // f. Xuất thông tin lập trình viên có lương cao nhất
    cout << "\nYEU CAU F: LAP TRINH VIEN LUONG CAO NHAT\n";
    hoanCau.xuatLTVLuongCaoNhat();

    // g. Xuất thông tin kiểm chứng viên có lương thấp nhất
    cout << "\nYEU CAU G: KIEM CHUNG VIEN LUONG THAP NHAT\n";
    hoanCau.xuatKCVLuongThapNhat();

    cout << "\n--- Chuong trinh ket thuc thanh cong ---" << endl;
    return 0;
}
