#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<time.h>
#include "SanPham.h"

NodeSanPham* taoNodeSanPham(SanPham spMoi) {
    NodeSanPham* newNode = (NodeSanPham*)malloc(sizeof(NodeSanPham));
    newNode->data = spMoi;
    newNode->next = NULL;
    return newNode;
}

void themVaoCuoiSP(NodeSanPham** head, SanPham spMoi) {
    NodeSanPham* newNode = taoNodeSanPham(spMoi);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    NodeSanPham* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void docFileSanPham(NodeSanPham** head, const char* tenFile) {
    FILE* f = fopen(tenFile, "r");
    if (f == NULL) {
        printf("[-] File san pham chua ton tai. Khoi tao kho trong.\n");
        return;
    }

    SanPham spTam;
    while (fscanf(f, "%[^|]|%[^|]|%d|%d|%lf|%lf\n", 
           spTam.maSP, spTam.tenSP, &spTam.soLuongTon, &spTam.nguongToiThieu, 
           &spTam.giaNhap, &spTam.giaXuat) == 6) {
        themVaoCuoiSP(head, spTam);
    }
    fclose(f);
    printf("[+] Da tai du lieu san pham tu file len RAM.\n");
}

void ghiFileSanPham(NodeSanPham* head, const char* tenFile) {
    FILE* f = fopen(tenFile, "w");
    if (f == NULL) {
        printf("[-] Loi mo file de ghi san pham!\n");
        return;
    }

    NodeSanPham* temp = head;
    while (temp != NULL) {
        // Ghi ca truong giaNhap va giaXuat phan tach nhau bang dau gach dung '|'
        fprintf(f, "%s|%s|%d|%d|%.0f|%.0f\n", 
                temp->data.maSP, temp->data.tenSP, temp->data.soLuongTon, 
                temp->data.nguongToiThieu, temp->data.giaNhap, temp->data.giaXuat);
        temp = temp->next;
    }
    fclose(f);
    printf("[+] Da luu danh sach san pham xuong file.\n");
}

void inDanhSachSP(NodeSanPham* head) {
    printf("\n========= DANH SACH SAN PHAM TRONG KHO =========\n");
    printf("%-10s | %-15s | %-10s | %-12s | %-12s | %-12s | %-15s\n", 
           "Ma SP", "Ten San Pham", "SL Ton", "Nguong Toi", "Gia Nhap", "Gia Xuat", "Gia Tri Ton (Von)");
    printf("-------------------------------------------------------------------------------------------------------------\n");
    
    NodeSanPham* temp = head;
    while (temp != NULL) {
        // Gia tri hang ton kho mac dinh duoc tinh dua tren Gia Nhap goc hang hoa
        double tongGiaTrivon = temp->data.soLuongTon * temp->data.giaNhap;

        printf("%-10s | %-15s | %-10d | %-12d | %-12.0f | %-12.0f | %-15.0f%s\n",
            temp->data.maSP,
            temp->data.tenSP,
            temp->data.soLuongTon,
            temp->data.nguongToiThieu,
            temp->data.giaNhap, 
            temp->data.giaXuat,        
            tongGiaTrivon,        
            (temp->data.soLuongTon < temp->data.nguongToiThieu) ? " [!] CANH BAO HET HANG" : "");
        temp = temp->next; 
    }
printf("-------------------------------------------------------------------------------------------------------------\n");
}

NodeSanPham* timKiemSanPham(NodeSanPham* head, const char* maSP) {
    NodeSanPham* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->data.maSP, maSP) == 0) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void xulyHoadonSP(NodeSanPham* head, NodeLichSu** danhSachLS, int loaiGiaoDich) {
    if (head == NULL) {
        printf("[-] Kho hang trong! Vui long nap du lieu kho truoc khi tao hoa don.\n");
        return;
    }

    struct HoaDon hd;
    hd.danhSachSP = NULL;
    hd.tongTien = 0;
    hd.loaiHD = loaiGiaoDich;

    printf("\n========= TAO HOA DON MOI =========\n");
    printf("Nhap ma hoa don: "); scanf("%s", hd.maHD);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (hd.loaiHD == 1) {
        printf("Nhap ten Nha Cung Cap (Nhap tu dau?): ");
    } else {
        printf("Nhap ten Khach Hang / Dai Ly (Xuat di dau?): ");
    }
    fgets(hd.noiGiaoNhan, sizeof(hd.noiGiaoNhan), stdin);
    hd.noiGiaoNhan[strcspn(hd.noiGiaoNhan, "\n")] = '\0';

    char tiepTuc = 'y';
    while (tiepTuc == 'y' || tiepTuc == 'Y') {
        char maTim[10];
        printf("\nNhap ma san pham muon cho vao hoa don: "); scanf("%s", maTim);

        NodeSanPham* spTrongKho = timKiemSanPham(head, maTim);
        if (spTrongKho == NULL) {
            printf("[-] San pham khong ton tai trong danh muc kho!\n");
        } else {
            int slYeuCau;
            printf("[+] Tim thay SP: %s (Ton hien tai: %d)\n", spTrongKho->data.tenSP, spTrongKho->data.soLuongTon);
            printf("Nhap so luong: "); scanf("%d", &slYeuCau);

            if (hd.loaiHD == 2 && slYeuCau > spTrongKho->data.soLuongTon) {
                printf("[-] Khong du hang trong kho de xuat! (Thieu %d san pham)\n", slYeuCau - spTrongKho->data.soLuongTon);
            } else {
                struct NodeChiTietHoaDon* newCT = (struct NodeChiTietHoaDon*)malloc(sizeof(struct NodeChiTietHoaDon));
                strcpy(newCT->maSP, spTrongKho->data.maSP);
                strcpy(newCT->tenSP, spTrongKho->data.tenSP);
                newCT->soLuong = slYeuCau;
                
                LichSu lsMoi;
                strcpy(lsMoi.maSP, spTrongKho->data.maSP);
                lsMoi.soLuong = slYeuCau;
                strcpy(lsMoi.maHD, hd.maHD);               
                strcpy(lsMoi.tenDoiTac, hd.noiGiaoNhan);
                time_t t = time(NULL);
                struct tm *tm_info = localtime(&t);
                strftime(lsMoi.ngayGiaoDich, sizeof(lsMoi.ngayGiaoDich), "%d/%m/%Y", tm_info);

                if (hd.loaiHD == 1) {
                    // Nhap hang -> ap gia nhap tu danh muc san pham vao chi tiet hoa don va lich su
                    newCT->donGia = spTrongKho->data.giaNhap;
                    spTrongKho->data.soLuongTon += slYeuCau;
                    strcpy(lsMoi.loaiGiaoDich, "NHAP");
lsMoi.donGiaGD = spTrongKho->data.giaNhap; 
                } else {
                    // Xuat hang -> ap gia xuat tu danh muc san pham vao chi tiet hoa don va lich su
                    newCT->donGia = spTrongKho->data.giaXuat;
                    spTrongKho->data.soLuongTon -= slYeuCau;
                    strcpy(lsMoi.loaiGiaoDich, "XUAT");
                    lsMoi.donGiaGD = spTrongKho->data.giaXuat;
                }
                
                newCT->next = hd.danhSachSP;
                hd.danhSachSP = newCT;

                hd.tongTien += (newCT->soLuong * newCT->donGia);
                
                themVaoCuoiLS(danhSachLS, lsMoi);
                printf("[+] Da them vao hoa don va ghi nhan lich su thanh cong.\n");
            }
        }
        printf("Tiep tuc them san pham vao hoa don? (y/n): ");
        scanf(" %c", &tiepTuc);
    }

    // --- IN KET QUA HOA DON CHI TIET ---
    printf("\n==================================================\n");
    printf("                  HOA DON CHI TIET                  \n");
    printf("Ma HD: %s | %s: %s\n", hd.maHD, (hd.loaiHD == 1) ? "Nguon Nhap" : "Noi Nhan", hd.noiGiaoNhan);
    printf("--------------------------------------------------\n");
    printf("%-10s | %-15s | %-6s | %-12s | %-12s\n", "Ma SP", "Ten SP", "SL", "Don Gia GD", "Thanh Tien");
    printf("--------------------------------------------------\n");
    
    struct NodeChiTietHoaDon* chay = hd.danhSachSP;
    while (chay != NULL) {
        printf("%-10s | %-15s | %-6d | %-12.0f | %-12.0f\n", chay->maSP, chay->tenSP, chay->soLuong, chay->donGia, chay->soLuong * chay->donGia);
        struct NodeChiTietHoaDon* tamXoa = chay;
        chay = chay->next;
        free(tamXoa); 
    }
    printf("--------------------------------------------------\n");
    printf("TONG TIEN HOA DON: %.0f VND\n", hd.tongTien);
    printf("==================================================\n");
    printf("[!] Luu y: So luong ton va lich su da cap nhat tren RAM. Hay chon chuc nang ghi file de luu lai.\n");
}

void giaiPhongSP(NodeSanPham** head) {
    NodeSanPham* current = *head;
    NodeSanPham* nextNode = NULL;

    while (current != NULL) {
        nextNode = current->next; 
        free(current);            
        current = nextNode;       
    }
    *head = NULL; 
    printf(" Da giai phong toan bo bo nho San Pham tren RAM.\n");
}

void inTongHopLichSuDoiTac(NodeLichSu* head) {
    if (head == NULL) {
        printf("[-] Nhat ky kho trong! Chua co lich su nhap xuat nao.\n");
        return;
    }
    
    printf("\n====================================================================\n");
    printf("         BANG TONG HOP LICH SU GIAO DICH (NHAP / XUAT)              \n");
    printf("====================================================================\n");
    printf("%-10s | %-20s | %-8s | %-10s | %-15s\n", "Ma HD", "Ten Doi Tac", "Loai GD", "Ma SP", "Tong Tien GD");
    printf("--------------------------------------------------------------------\n");

    NodeLichSu* temp = head;
    double tongDoanhThuXuat = 0;
    double tongChiPhiNhap = 0;

    while (temp != NULL) {
        double tongTienGiaoDich = temp->data.soLuong * temp->data.donGiaGD;
        
        printf("%-10s | %-20s | %-8s | %-10s | %-15.0f VND\n", 
               temp->data.maHD, 
               temp->data.tenDoiTac, 
               temp->data.loaiGiaoDich, 
               temp->data.maSP,
               tongTienGiaoDich);
            
        if (strcmp(temp->data.loaiGiaoDich, "NHAP") == 0) {
            tongChiPhiNhap += tongTienGiaoDich;
        } else if (strcmp(temp->data.loaiGiaoDich, "XUAT") == 0) {
            tongDoanhThuXuat += tongTienGiaoDich;
        }

        temp = temp->next;
    }
    
    printf("--------------------------------------------------------------------\n");
    printf("[+] Tong tien da chi de NHAP HANG: %.0f VND\n", tongChiPhiNhap);
    printf("[+] Tong tien da thu khi XUAT HANG: %.0f VND\n", tongDoanhThuXuat);
    printf("====================================================================\n");
}
