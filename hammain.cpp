// ==================== HAM MAIN ====================

int main() {
    GiaiThi giai("CUOC THI TAI NANG");
    int chon;

    do {
        cout << "\n========== MENU QUAN LY CUOC THI ==========\n";
        cout << "1. Dang ky thi sinh\n";
        cout << "2. Dang ky giam khao\n";
        cout << "3. Xuat danh sach thi sinh\n";
        cout << "4. Chay toan bo cuoc thi\n";
        cout << "5. Xem bang xep hang\n";
        cout << "6. Them vong thi\n";
        cout << "0. Thoat\n";

        chon = nhapSoNguyen("Nhap lua chon: ", 0, 6);

        switch (chon) {
        case 1:
            giai.themThiSinh();
            break;
        case 2:
            giai.dangKyGiamKhao();
            break;
        case 3:
            giai.xuatDanhSachThiSinh();
            break;
        
        case 4:
            giai.chayGiai();
            break;
        case 5:
            giai.xepHang();
            break;
        case 6:
            giai.themVongThi();
            break;
        case 0:
            cout << "Da thoat chuong trinh!\n";
            break;
        }
    } while (chon != 0);

    return 0;
}
