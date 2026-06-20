#ifndef SANPHAM_H
#define SANPHAM_H

#include "LichSu.h"

typedef struct {
    char maSP[10];
    char tenSP[50];
    int soLuongTon;
    int nguongToiThieu;
    double giaNhap;       
    double giaXuat;       
} SanPham;

typedef struct NodeSanPham {
    SanPham data;
    struct NodeSanPham* next;
} NodeSanPham;

struct NodeChiTietHoaDon {
    char maSP[10];
    char tenSP[50];
    int soLuong;
    double donGia;
    struct NodeChiTietHoaDon* next;
};

struct HoaDon {
    char maHD[10];
    int loaiHD;           // 1: Nhap, 2: Xuat
    char noiGiaoNhan[50];
    struct NodeChiTietHoaDon* danhSachSP; 
    double tongTien;
};

NodeSanPham* taoNodeSanPham(SanPham spMoi);
void themVaoCuoiSP(NodeSanPham** head, SanPham spMoi);
void docFileSanPham(NodeSanPham** head, const char* tenFile);
void ghiFileSanPham(NodeSanPham* head, const char* tenFile);
void inDanhSachSP(NodeSanPham* head);
void xulyHoadonSP(NodeSanPham* head, NodeLichSu** danhSachLS, int loaiGiaoDich);
void giaiPhongSP(NodeSanPham** head);
void inTongHopLichSuDoiTac(NodeLichSu* head);
NodeSanPham* timKiemSanPham(NodeSanPham* head, const char* maSP);

#endif
