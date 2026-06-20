#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "LichSu.h"

NodeLichSu* TaoNodeLichSu(LichSu lsMoi) {
    NodeLichSu* newNode = (NodeLichSu*)malloc(sizeof(NodeLichSu));
    newNode->data = lsMoi;
    newNode->next = NULL;
    return newNode;
}

void themVaoCuoiLS(NodeLichSu** head, LichSu lsMoi) {
    NodeLichSu* newNode = TaoNodeLichSu(lsMoi);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    NodeLichSu* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void docFileLichSu(NodeLichSu** head, const char* tenFile) {
    FILE* f = fopen(tenFile, "r");
    if (f == NULL) {
        printf("[-] File lich su chua ton tai. Khoi tao lich su trong.\n");
        return;
    }

    LichSu lsTam;
    while (fscanf(f, "%[^|]|%[^|]|%d|%lf|%[^\n]\n", 
           lsTam.maSP, lsTam.loaiGiaoDich, &lsTam.soLuong, &lsTam.donGiaGD, lsTam.ngayGiaoDich) == 5) {
        themVaoCuoiLS(head, lsTam);
    }
    fclose(f);
    printf("[+] Da tai du lieu lich su tu file len RAM.\n");
}

void ghiFileLichSu(NodeLichSu* head, const char* tenFile) {
    FILE* f = fopen(tenFile, "w");
    if (f == NULL) {
        printf("[-] Loi mo file de ghi lich su!\n");
        return;
    }

    NodeLichSu* temp = head;
    while (temp != NULL) {
        fprintf(f, "%s|%s|%d|%.0f|%s\n", 
                temp->data.maSP, temp->data.loaiGiaoDich, temp->data.soLuong, temp->data.donGiaGD, temp->data.ngayGiaoDich);
        temp = temp->next;
    }
    fclose(f);
    printf("[+] Da luu lich su giao dich xuong file.\n");
}

void InDanhSachLichSu(NodeLichSu* head) {
    if (head == NULL) {
        printf("\n[Thong bao]: Lich su giao dich hien tai dang trong rong!\n");
        return;
    }
    NodeLichSu* temp = head;
    printf("\n===================== LICH SU GIAO DICH NHAP XUAT =====================\n");
    printf("%-10s | %-10s | %-10s | %-12s | %-15s | %-15s\n", "MA SP", "LOAI GD", "SO LUONG", "DON GIA GD", "THANH TIEN", "NGAY GD");
    printf("---------------------------------------------------------------------------------------\n");
    
    while (temp != NULL) {
        double thanhTien = temp->data.soLuong * temp->data.donGiaGD;
        printf("%-10s | %-10s | %-10d | %-12.0f | %-15.0f | %-15s\n", 
               temp->data.maSP, 
               temp->data.loaiGiaoDich, 
               temp->data.soLuong, 
               temp->data.donGiaGD,
               thanhTien,
               temp->data.ngayGiaoDich);
        temp = temp->next;
    }
    printf("---------------------------------------------------------------------------------------\n");
}

void giaiPhongLS(NodeLichSu** head) {
    NodeLichSu* current = *head;
    NodeLichSu* nextNode = NULL;

    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
    *head = NULL;
    printf("[+] Da giai phong toan bo bo nho Lich Su tren RAM.\n");
}
void inLichSuTheoThangNam(NodeLichSu* head, const char* thoiGianCanTim) {
    printf("\n========= NHAT KY GIAO DICH THANG %s =========\n", thoiGianCanTim);
    printf("%-10s | %-10s | %-15s | %-15s\n", "Ma SP", "So Luong", "Loai GD", "Ngay GD");
    printf("-----------------------------------------------------------\n");

    NodeLichSu* temp = head;
    int timThay = 0;

    while (temp != NULL) {
        if (strstr(temp->data.ngayGiaoDich, thoiGianCanTim) != NULL) {
            printf("%-10s | %-10d | %-15s | %-15s\n", 
                   temp->data.maSP, temp->data.soLuong, temp->data.loaiGiaoDich, temp->data.ngayGiaoDich);
            timThay = 1;
        }
        temp = temp->next;
    }

    if (timThay == 0) {
        printf("[-] Khong co giao dich nao trong thoi gian %s.\n", thoiGianCanTim);
    }
    printf("-----------------------------------------------------------\n");
}


void inBaoCaoDoiTacChiTiet(NodeLichSu* head) {
    if (head == NULL) {
        printf("[-] Nhat ky kho trong! Chua co giao dich nao duoc thuc hien.\n");
        return;
    }
    printf("\n======================================================================\n");
    printf("         BAO CAO DOITAC KHACH HANG & CHI TIET SAN PHAM NHAP/XUAT       \n");
    printf("======================================================================\n");
    printf("%-10s | %-20s | %-8s | %-15s | %-8s\n", "Ma HD", "Ten Doi Tac", "Loai GD", "SanPham ThucHien", "SL Xuat/Nhap");
    printf("----------------------------------------------------------------------\n");

    NodeLichSu* temp = head;
    while (temp != NULL) {
        printf("%-10s | %-20s | %-8s | %-15s | %-8d\n", 
               temp->data.maHD, 
               temp->data.tenDoiTac, 
               temp->data.loaiGiaoDich, 
               temp->data.maSP, 
               temp->data.soLuong);
        temp = temp->next;
    }
    printf("----------------------------------------------------------------------\n");
}
