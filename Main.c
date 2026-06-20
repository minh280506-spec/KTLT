#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SanPham.h"
#include "LichSu.h"

const char* FILE_SP = "sanpham.txt";
const char* FILE_LS = "lichsu.txt";

int main() {
    NodeSanPham* danhSachSP = NULL;
    NodeLichSu* danhSachLS = NULL;
    docFileSanPham(&danhSachSP, FILE_SP);
    docFileLichSu(&danhSachLS, FILE_LS);
   
    int LuaChon;
    do {
        printf("\n**************** MENU ****************");
        printf("\n1. Xem danh sach san pham hien tai");
        printf("\n2. Them san pham moi vao kho");
        printf("\n3. Tim kiem san pham theo ma"); 
        printf("\n4. Nhap hang (Tang ton kho + Ghi lich su)"); 
        printf("\n5. Xuat hang (Giam ton kho + Ghi lich su)"); 
        printf("\n6. Xem lich su nhap xuat");               
        printf("\n0. Luu va Thoat chuong trinh");
        printf("\n=============================================");
        printf("\nNhap lua chon cua ban: ");
        fflush(stdout);
        scanf("%d", &LuaChon);
        getchar(); 
        
        switch(LuaChon) {
            case 1:
                inDanhSachSP(danhSachSP);
                break;
                
            case 2: {
                SanPham spMoi;
                printf("\n========= THEM SAN PHAM MOI =========\n");
                printf("Nhap ma san pham: "); scanf("%s", spMoi.maSP);
                getchar(); 
                printf("Nhap ten san pham: "); fgets(spMoi.tenSP, sizeof(spMoi.tenSP), stdin);
                spMoi.tenSP[strcspn(spMoi.tenSP, "\n")] = '\0';
    
                printf("Nhap so luong ton ban dau: "); scanf("%d", &spMoi.soLuongTon);
                printf("Nhap nguong toi thieu: "); scanf("%d", &spMoi.nguongToiThieu);
    
                printf("Nhap gia NHAP (Gia von): "); scanf("%lf", &spMoi.giaNhap);
                printf("Nhap gia XUAT (Gia ban): "); scanf("%lf", &spMoi.giaXuat);
    
                themVaoCuoiSP(&danhSachSP, spMoi);
                printf("[+] Da them san pham vao bo nho RAM.\n");
                break;
            }
            
            case 3: { 
                char maTim[10];
                printf("Nhap ma san pham can tim: ");
                fgets(maTim, sizeof(maTim), stdin);
                maTim[strcspn(maTim, "\n")] = '\0';
                
                NodeSanPham* spFound = timKiemSanPham(danhSachSP, maTim);
                if (spFound == NULL) {
                    printf("[-] Khong tim thay san pham co ma: %s\n", maTim);
                } else {
                    printf("[+] Thong tin san pham tim thay:\n");
                    printf(" - Ma SP: %s\n", spFound->data.maSP);
                    printf(" - Ten SP: %s\n", spFound->data.tenSP);
                    printf(" - So luong ton: %d\n", spFound->data.soLuongTon);
                    printf(" - Nguong toi thieu: %d\n", spFound->data.nguongToiThieu);
                    printf(" - Gia Nhap: %.0f VND\n", spFound->data.giaNhap);
printf(" - Gia Xuat: %.0f VND\n", spFound->data.giaXuat);
                }
                break;
            }
            
            case 4: {
                xulyHoadonSP(danhSachSP, &danhSachLS, 1);
                break;
            }
            
            case 5: { 
                xulyHoadonSP(danhSachSP, &danhSachLS, 2);
                break;
            }
            
        case 6: {
            int luaChonLS;
            printf("\n========== TUY CHON XEM LICH SU & DOITAC ==========\n");
            printf("1. Xem toan bo lich su nhap xuat\n");
            printf("2. Xem loc lich su theo Thang/Nam\n");
            printf("3. Danh sach Doi tac (Khach hang/Nha cung cap) & Chi tiet hang hoa\n");
            printf("Nhap lua chon cua ban (1-3): ");
            scanf("%d", &luaChonLS);
            
            switch(luaChonLS) {
                case 1: {
                    printf("\n========= TOAN BO LICH SU GIAO DICH =========\n");
                    InDanhSachLichSu(danhSachLS); 
                    break;
                }
                case 2: {
                    char thangNam[15];
                    printf("Nhap Thang va Nam muon xem (Dinh dang: MM/YYYY, VD: 06/2026): ");
                    scanf("%s", thangNam);
                    inLichSuTheoThangNam(danhSachLS, thangNam);
                    break;
                }
                case 3: {
                    inTongHopLichSuDoiTac(danhSachLS);
                    break;
                }
                default:
                    printf("[-] Lua chon menu lich su khong hop le!\n");
                    break;
            }
            break;
        }
                
            case 0: 
                printf("\n Dang luu du lieu truoc khi dong chuong trinh...\n");
                ghiFileSanPham(danhSachSP, FILE_SP);
                ghiFileLichSu(danhSachLS, FILE_LS);
                giaiPhongSP(&danhSachSP);
                giaiPhongLS(&danhSachLS);
                break;

            default:
                printf("[-] Lua chon khong hop le! Vui long nhap lai.\n");      
        } 
    } while (LuaChon != 0);
    return 0;
}
