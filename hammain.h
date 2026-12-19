int main() {
    GiaiThi giai("CUOC THI TAI NANG");

    int chon;
    do {
        cout << "\n\n============================================\n";
        cout << "          CHUONG TRINH QUAN LY CUOC THI\n";
        cout << "============================================\n";
        cout << "1. Dang ky thi sinh\n";
        cout << "2. Hien thi danh sach thi sinh\n";
        cout << "3. Them giam khao\n";
        cout << "4. Hien thi danh sach giam khao\n";
        cout << "5. Them thong tin vong thi\n";
        cout << "6. Hien thi thong tin cac vong thi\n";
        cout << "7. Tao vong tinh diem va xep hang\n";
        cout << "8. Chay tat ca cac vong thi\n";
        cout << "9. Xem tong ket diem thi sinh\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "============================================\n";

        chon = nhapSoNguyen("Nhap lua chon: ", 0);

        switch (chon) {
            case 1:
                giai.dangKyThiSinh();
                break;
            case 2:
                giai.hienThiThiSinh();
                break;
            case 3:
                giai.themGiamKhaoTuBanPhim();
                break;
            case 4:
                giai.hienThiGiamKhao();
                break;
            case 5:
                giai.taoThongTinVong();
                break;
            case 6:
                giai.hienThiThongTinVong();
                break;
            case 7:
                giai.taoVongXetHang();
                break;
            case 8:
                giai.chayTatCaVong();
                break;
            case 9:
                giai.hienThiBangDiem();
                break;
            case 0:
                cout << "Da thoat chuong trinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);

    return 0;
}
