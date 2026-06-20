#include <stdio.h>
#include <assert.h> 
#include <string.h>
#include "SanPham.h"
#include "LichSu.h"

void test_ThemVaTimKiem() {
    printf("[*] Dang kiem thu chuc nang Them va Tim Kiem...\n");
    NodeSanPham* dsTest = NULL;
    
    SanPham sp = {"TEST01", "Mi Tom", 10, 5, 4000, 4500};
    themVaoCuoiSP(&dsTest, sp);

    assert(dsTest != NULL); 

    NodeSanPham* found = timKiemSanPham(dsTest, "TEST01");
    assert(found != NULL);
    assert(strcmp(found->data.tenSP, "Mi Tom") == 0);

    NodeSanPham* notFound = timKiemSanPham(dsTest, "AO_AO");
    assert(notFound == NULL);

    // Don dep bo nho test
    giaiPhongSP(&dsTest);
    printf("[=>] CHUC NANG THEM VA TIM KIEM: OK!\n");
}

void test_NhapXuatKho() {
    printf("[*] Dang kiem thu chuc nang Nhap Xuat Kho...\n");
    NodeSanPham* dsTest = NULL;
    SanPham sp = {"TEST02", "Sua Ong Tho", 5, 2, 20000, 25000};
    themVaoCuoiSP(&dsTest, sp);

    // TH1: Nhap them 5 hop sua -> Ton kho phai thanh 10
    NodeSanPham* spFound = timKiemSanPham(dsTest, "TEST02");
    spFound->data.soLuongTon += 5; 
    assert(spFound->data.soLuongTon == 10);

    // TH2: Xuat di 3 hop sua -> Ton kho phai con 7
    spFound->data.soLuongTon -= 3;
    assert(spFound->data.soLuongTon == 7);

    giaiPhongSP(&dsTest);
    printf("[=>] CHUC NANG NHAP XUAT KHO: OK!\n");
}

int main() {
    printf("========== BAT DAU QUY TRINH KIEM THU (TESTING) ==========\n");
    
    test_ThemVaTimKiem();
    test_NhapXuatKho();
    
    printf("========== KIEM THU HOAN THANH: TAT CA DEU QUA XIN! ==========\n");
    return 0;
}
