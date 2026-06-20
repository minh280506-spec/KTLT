#ifndef LICHSU_H
#define LICHSU_H

typedef struct {
    char maSP[10];
    char loaiGiaoDich[10];
    int soLuong;
    double donGiaGD;      
    char ngayGiaoDich[30];
    char maHD[20];
    char tenDoiTac[50];
} LichSu;

typedef struct NodeLichSu {
    LichSu data;
    struct NodeLichSu* next;
} NodeLichSu;

NodeLichSu* TaoNodeLichSu(LichSu lsMoi);
void InDanhSachLichSu(NodeLichSu* head);
void themVaoCuoiLS(NodeLichSu** head, LichSu lsMoi);
void docFileLichSu(NodeLichSu** head, const char* tenFile);
void ghiFileLichSu(NodeLichSu* head, const char* tenFile);
void giaiPhongLS(NodeLichSu** head);
void inLichSuTheoThangNam(NodeLichSu* head, const char* thoiGianCanTim);

#endif
