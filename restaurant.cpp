#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

int nhapSoNguyen(string loiMoi, int minVal, int maxVal) {
    string s;
    while (1) {
        cout << loiMoi;
        getline(cin, s);

        while (s.length() > 0 && (s[0] == ' ' || s[0] == '\t')) {
            s.erase(0, 1);
        }
        while (s.length() > 0 && (s[s.length() - 1] == ' ' || s[s.length() - 1] == '\t' || s[s.length() - 1] == '\r')) {
            s.erase(s.length() - 1, 1);
        }

        if (s.length() == 0) {
            cout << "Khong duoc de trong, nhap lai!\n";
            continue;
        }

        int hopLe = 1;
        int i = 0;
        if (s[0] == '-') {
            if (s.length() == 1) hopLe = 0;
            i = 1;
        }
        for (; i < (int)s.length(); i++) {
            if (s[i] < '0' || s[i] > '9') {
                hopLe = 0;
                break;
            }
        }
        if (hopLe == 0) {
            cout << "Chi duoc nhap so!\n";
            continue;
        }

        long val = strtol(s.c_str(), NULL, 10);
        if (val < minVal || val > maxVal) {
            cout << "Nhap so trong khoang [" << minVal << ", " << maxVal << "]!\n";
            continue;
        }
        return (int)val;
    }
}

string nhapChuoi(string loiMoi) {
    string s;
    while (1) {
        cout << loiMoi;
        getline(cin, s);
        if (s.length() > 0) return s;
        cout << "Khong duoc de trong!\n";
    }
}

// ==================== LOP CO SO TRUU TUONG: MON ====================
class Mon {
protected:
    string maMon;
    string tenMon;
    double gia;
    string trangThai; 

public:
    Mon() {
        maMon = "";
        tenMon = "";
        gia = 0;
        trangThai = "Cho lam";
    }

    Mon(string ma, string ten, double g) {
        maMon = ma;
        tenMon = ten;
        gia = g;
        trangThai = "Cho lam";
    }

    virtual ~Mon() {}

    string getMaMon() { return maMon; }
    string getTenMon() { return tenMon; }
    double getGia() { return gia; }
    string getTrangThai() { return trangThai; }
    void setTrangThai(string tt) { trangThai = tt; }

    // Ham ao thuan tuy (lop truu tuong)
    virtual int thoiGianChuanBi() = 0;
    virtual string phuTrach() = 0;
    virtual Mon* saoChep() = 0;

    virtual void hienThi() {
        cout << "[" << maMon << "] " << tenMon
             << " | Tram: " << phuTrach()
             << " | Gia: " << (long)gia << "d"
             << " | TG: " << thoiGianChuanBi() << "p"
             << " | TT: " << trangThai << endl;
    }
};

// ==================== CAC LOP DAN XUAT TU MON ====================
class MonAn : public Mon {
protected:
    int coCay; // 1: cay, 0: khong cay

public:
    MonAn(string ma, string ten, double g, int cay) : Mon(ma, ten, g) {
        coCay = cay;
    }

    int thoiGianChuanBi() {
        if (coCay == 1) return 12;
        return 10;
    }

    string phuTrach() {
        return "BepNong";
    }

    Mon* saoChep() {
        return new MonAn(maMon, tenMon, gia, coCay);
    }
};

class MonNuong : public MonAn {
protected:
    int phutNuongThem;

public:
    MonNuong(string ma, string ten, double g, int cay, int phut) : MonAn(ma, ten, g, cay) {
        phutNuongThem = phut;
    }

    int thoiGianChuanBi() {
        return MonAn::thoiGianChuanBi() + phutNuongThem;
    }

    string phuTrach() {
        return "BepNong";
    }

    Mon* saoChep() {
        return new MonNuong(maMon, tenMon, gia, coCay, phutNuongThem);
    }
};

class MonNuongBBQ : public MonNuong {
private:
    string loaiSot;

public:
    MonNuongBBQ(string ma, string ten, double g, string sot) : MonNuong(ma, ten, g, 0, 8) {
        loaiSot = sot;
    }

    int thoiGianChuanBi() {
        return MonNuong::thoiGianChuanBi() + 4;
    }

    string phuTrach() {
        return "BepNong";
    }

    Mon* saoChep() {
        return new MonNuongBBQ(maMon, tenMon, gia, loaiSot);
    }
};

class DoUong : public Mon {
private:
    int thuocBepLanh; // 1: BepLanh, 0: QuayBar

public:
    DoUong(string ma, string ten, double g, int bepLanh) : Mon(ma, ten, g) {
        thuocBepLanh = bepLanh;
    }

    int thoiGianChuanBi() {
        if (thuocBepLanh == 1) return 4;
        return 3;
    }

    string phuTrach() {
        if (thuocBepLanh == 1) return "BepLanh";
        return "QuayBar";
    }

    Mon* saoChep() {
        return new DoUong(maMon, tenMon, gia, thuocBepLanh);
    }
};

// ==================== LOP MONFACTORY ====================
class MonFactory {
public:
    static Mon* taoMon(string loai, string ma, string ten, double gia) {
        if (loai == "MON_AN") return new MonAn(ma, ten, gia, 0);
        if (loai == "MON_NUONG") return new MonNuong(ma, ten, gia, 1, 5);
        if (loai == "BBQ") return new MonNuongBBQ(ma, ten, gia, "Sot BBQ");
        if (loai == "DO_UONG") return new DoUong(ma, ten, gia, 0);
        if (loai == "BEP_LANH") return new DoUong(ma, ten, gia, 1);
        return NULL;
    }
};

// ==================== OBSERVER: DONGOI & TRAMBEP ====================
class DonGoi;

class TramBep {
protected:
    string tenTram;
    string maPhuTrach;
    int dsBanCho[200];
    Mon* dsMonCho[200];
    int soLuongCho;

public:
    TramBep(string ten, string ma) {
        tenTram = ten;
        maPhuTrach = ma;
        soLuongCho = 0;
    }

    virtual ~TramBep() {}

    string getTenTram() { return tenTram; }

    virtual void capNhat(const DonGoi& don) = 0;

    void themVaoHangDoi(int soBan, Mon* m) {
        if (soLuongCho < 200) {
            dsBanCho[soLuongCho] = soBan;
            dsMonCho[soLuongCho] = m;
            soLuongCho++;
        }
    }

    void xemHangDoi() {
        cout << "\n--- " << tenTram << " (" << maPhuTrach << ") ---\n";
        int coMon = 0;
        int stt = 1;
        for (int i = 0; i < soLuongCho; i++) {
            Mon* m = dsMonCho[i];
            if (m != NULL && m->getTrangThai() != "Da huy" && m->getTrangThai() != "Da xong") {
                cout << stt++ << ". Ban " << dsBanCho[i]
                     << " - " << m->getTenMon()
                     << " (" << m->thoiGianChuanBi() << "p) ["
                     << m->getTrangThai() << "]\n";
                coMon = 1;
            }
        }
        if (coMon == 0) {
            cout << "Khong co mon cho.\n";
        }
    }

    int baoMonXong(int soBan, string& tenMonXong) {
        for (int i = 0; i < soLuongCho; i++) {
            if (dsBanCho[i] == soBan && dsMonCho[i] != NULL) {
                Mon* m = dsMonCho[i];
                if (m->getTrangThai() != "Da huy" && m->getTrangThai() != "Da xong") {
                    m->setTrangThai("Da xong");
                    tenMonXong = m->getTenMon();
                    return 1;
                }
            }
        }
        return 0;
    }
};

class DonGoi {
private:
    int soBan;
    Mon* monMoi;
    TramBep* dsTram[10];
    int soTram;

public:
    DonGoi(int ban) {
        soBan = ban;
        monMoi = NULL;
        soTram = 0;
    }

    int getSoBan() const { return soBan; }
    Mon* getMonMoi() const { return monMoi; }

    void dangKy(TramBep* tram) {
        if (tram == NULL) return;
        for (int i = 0; i < soTram; i++) {
            if (dsTram[i] == tram) return;
        }
        if (soTram < 10) {
            dsTram[soTram++] = tram;
        }
    }

    void huyDangKy(TramBep* tram) {
        for (int i = 0; i < soTram; i++) {
            if (dsTram[i] == tram) {
                for (int j = i; j < soTram - 1; j++) {
                    dsTram[j] = dsTram[j + 1];
                }
                soTram--;
                return;
            }
        }
    }

    void guiMon(Mon* m) {
        monMoi = m;
        thongBao();
    }

    void thongBao() {
        for (int i = 0; i < soTram; i++) {
            dsTram[i]->capNhat(*this);
        }
    }
};

class BepNong : public TramBep {
public:
    BepNong() : TramBep("Bep Nong", "BepNong") {}

    void capNhat(const DonGoi& don) {
        Mon* m = don.getMonMoi();
        if (m != NULL && m->phuTrach() == maPhuTrach) {
            m->setTrangThai("Dang lam");
            themVaoHangDoi(don.getSoBan(), m);
        }
    }
};

class BepLanh : public TramBep {
public:
    BepLanh() : TramBep("Bep Lanh", "BepLanh") {}

    void capNhat(const DonGoi& don) {
        Mon* m = don.getMonMoi();
        if (m != NULL && m->phuTrach() == maPhuTrach) {
            m->setTrangThai("Dang lam");
            themVaoHangDoi(don.getSoBan(), m);
        }
    }
};

class QuayBar : public TramBep {
public:
    QuayBar() : TramBep("Quay Bar", "QuayBar") {}

    void capNhat(const DonGoi& don) {
        Mon* m = don.getMonMoi();
        if (m != NULL && m->phuTrach() == maPhuTrach) {
            m->setTrangThai("Dang lam");
            themVaoHangDoi(don.getSoBan(), m);
        }
    }
};

// ==================== LOP BAN ====================
class Ban {
private:
    int soBan;
    int dangMo; // 1: dang mo, 0: trong
    Mon* dsMon[100];
    int soMon;

public:
    Ban() {
        soBan = 1;
        dangMo = 0;
        soMon = 0;
    }

    ~Ban() {
        xoaHetMon();
    }

    void setSoBan(int so) { soBan = so; }
    int getSoBan() { return soBan; }
    int getDangMo() { return dangMo; }
    int getSoMon() { return soMon; }
    Mon* getMon(int i) { return dsMon[i]; }

    void xoaHetMon() {
        for (int i = 0; i < soMon; i++) {
            delete dsMon[i];
            dsMon[i] = NULL;
        }
        soMon = 0;
    }

    void moBan() {
        xoaHetMon();
        dangMo = 1;
    }

    void dongBan() {
        xoaHetMon();
        dangMo = 0;
    }

    void themMon(Mon* m) {
        if (dangMo == 0) moBan();
        if (soMon < 100) {
            dsMon[soMon++] = m;
        }
    }

    void hienThiMon() {
        if (soMon == 0) {
            cout << "Ban chua co mon nao.\n";
            return;
        }
        for (int i = 0; i < soMon; i++) {
            cout << (i + 1) << ". ";
            dsMon[i]->hienThi();
        }
    }

    int huyMon(int stt, string& tenHuy) {
        if (stt < 1 || stt > soMon) return 0;
        Mon* m = dsMon[stt - 1];
        if (m->getTrangThai() == "Da xong" || m->getTrangThai() == "Da huy") {
            return 0;
        }
        tenHuy = m->getTenMon();
        m->setTrangThai("Da huy");
        return 1;
    }

    double tinhTienMon() {
        double tong = 0;
        for (int i = 0; i < soMon; i++) {
            if (dsMon[i]->getTrangThai() != "Da huy") {
                tong += dsMon[i]->getGia();
            }
        }
        return tong;
    }
};

// ==================== LOP NHA HANG ====================
class NhaHang {
private:
    Ban dsBan[10];
    int soBan;
    Mon* thucDon[20];
    int soMonTD;

    BepNong bepNong;
    BepLanh bepLanh;
    QuayBar quayBar;

    string tenMonTK[50];
    int soLuongTK[50];
    int soMonTK;

public:
    NhaHang(int sb) {
        soBan = sb;
        for (int i = 0; i < soBan; i++) {
            dsBan[i].setSoBan(i + 1);
        }

        soMonTD = 0;
        thucDon[soMonTD++] = MonFactory::taoMon("MON_AN", "MA01", "Com chien hai san", 60000);
        thucDon[soMonTD++] = MonFactory::taoMon("MON_NUONG", "MN01", "Ga nuong mat ong", 120000);
        thucDon[soMonTD++] = MonFactory::taoMon("BBQ", "BBQ01", "Suon nuong BBQ", 180000);
        thucDon[soMonTD++] = MonFactory::taoMon("DO_UONG", "DU01", "Tra dao cam sa", 40000);
        thucDon[soMonTD++] = MonFactory::taoMon("BEP_LANH", "BL01", "Salad ca hoi", 75000);

        soMonTK = 0;
    }

    ~NhaHang() {
        for (int i = 0; i < soMonTD; i++) {
            delete thucDon[i];
        }
    }

    void inThucDon() {
        cout << "\n--- THUC DON ---\n";
        for (int i = 0; i < soMonTD; i++) {
            cout << (i + 1) << ". ";
            thucDon[i]->hienThi();
        }
    }

    void guiMonChoBep(int banSo, int chonMon) {
        Mon* monMoi = thucDon[chonMon - 1]->saoChep();
        dsBan[banSo - 1].themMon(monMoi);

        DonGoi don(banSo);
        don.dangKy(&bepNong);
        don.dangKy(&bepLanh);
        don.dangKy(&quayBar);
        don.guiMon(monMoi);
    }

    void chucNangMoBanVaGoiMon() {
        int banSo = nhapSoNguyen("Nhap so ban (1-10): ", 1, soBan);
        if (dsBan[banSo - 1].getDangMo() == 0) {
            dsBan[banSo - 1].moBan();
            cout << "Da mo ban " << banSo << ".\n";
        }
        inThucDon();
        int chon = nhapSoNguyen("Chon mon (0 de dung): ", 0, soMonTD);
        while (chon != 0) {
            guiMonChoBep(banSo, chon);
            cout << "Da chuyen mon den tram bep!\n";
            chon = nhapSoNguyen("Chon mon tiep (0 de dung): ", 0, soMonTD);
        }
    }

    void chucNangThemHuyMon() {
        int banSo = nhapSoNguyen("Nhap so ban: ", 1, soBan);
        if (dsBan[banSo - 1].getDangMo() == 0) {
            cout << "Loi: Ban chua mo!\n";
            return;
        }
        cout << "1. Them mon\n2. Huy mon\n";
        int loai = nhapSoNguyen("Chon (1-2): ", 1, 2);
        if (loai == 1) {
            inThucDon();
            int chon = nhapSoNguyen("Chon mon can them: ", 1, soMonTD);
            guiMonChoBep(banSo, chon);
            cout << "Da them mon!\n";
        } else {
            dsBan[banSo - 1].hienThiMon();
            int stt = nhapSoNguyen("Chon STT mon can huy (0 de quay lai): ", 0, 100);
            if (stt == 0) return;
            string tenHuy;
            if (dsBan[banSo - 1].huyMon(stt, tenHuy) == 1) {
                cout << "Da huy mon: " << tenHuy << endl;
            } else {
                cout << "Loi: Khong huy duoc mon nay!\n";
            }
        }
    }

    void chucNangXemHangDoi() {
        bepNong.xemHangDoi();
        bepLanh.xemHangDoi();
        quayBar.xemHangDoi();
    }

    void chucNangBaoMonXong() {
        cout << "1. Bep Nong\n2. Bep Lanh\n3. Quay Bar\n";
        int tram = nhapSoNguyen("Chon tram: ", 1, 3);
        int banSo = nhapSoNguyen("Nhap so ban: ", 1, soBan);
        string tenMon;
        int ok = 0;

        if (tram == 1) ok = bepNong.baoMonXong(banSo, tenMon);
        else if (tram == 2) ok = bepLanh.baoMonXong(banSo, tenMon);
        else ok = quayBar.baoMonXong(banSo, tenMon);

        if (ok == 1) {
            cout << "Da bao xong mon: " << tenMon << " cho ban " << banSo << endl;
        } else {
            cout << "Khong co mon dang cho cua ban " << banSo << " o tram nay!\n";
        }
    }

    void congThongKe(string tenMon) {
        for (int i = 0; i < soMonTK; i++) {
            if (tenMonTK[i] == tenMon) {
                soLuongTK[i]++;
                return;
            }
        }
        if (soMonTK < 50) {
            tenMonTK[soMonTK] = tenMon;
            soLuongTK[soMonTK] = 1;
            soMonTK++;
        }
    }

    void chucNangThanhToan() {
        int banSo = nhapSoNguyen("Nhap so ban thanh toan: ", 1, soBan);
        if (dsBan[banSo - 1].getDangMo() == 0) {
            cout << "Loi: Ban dang trong!\n";
            return;
        }

        double tienMon = dsBan[banSo - 1].tinhTienMon();
        if (tienMon <= 0) {
            cout << "Loi: Ban chua co mon hop le de thanh toan!\n";
            return;
        }

        double phuThu = tienMon * 0.05; // Phu thu dich vu 5%
        double tongTam = tienMon + phuThu;

        string maKM = nhapChuoi("Nhap ma khuyen mai (NONE neu khong co, GIAM10 giam 10%): ");
        double giamGia = 0;
        if (maKM == "GIAM10") {
            giamGia = tongTam * 0.10;
        }
        double phaiTra = tongTam - giamGia;
        if (phaiTra < 0) phaiTra = 0;

        for (int i = 0; i < dsBan[banSo - 1].getSoMon(); i++) {
            Mon* m = dsBan[banSo - 1].getMon(i);
            if (m != NULL && m->getTrangThai() != "Da huy") {
                congThongKe(m->getTenMon());
            }
        }

        cout << "\n=== HOA DON BAN " << banSo << " ===\n";
        dsBan[banSo - 1].hienThiMon();
        cout << "Tien mon: " << (long)tienMon << "d\n";
        cout << "Phu thu (5%): " << (long)phuThu << "d\n";
        cout << "Khuyen mai: -" << (long)giamGia << "d\n";
        cout << "Tong thanh toan: " << (long)phaiTra << "d\n";

        dsBan[banSo - 1].dongBan();
        cout << "Thanh toan thanh cong, da dong ban!\n";
    }

    void chucNangThongKe() {
        cout << "\n=== THONG KE MON BAN CHAY ===\n";
        if (soMonTK == 0) {
            cout << "Chua co du lieu!\n";
            return;
        }
        for (int i = 0; i < soMonTK - 1; i++) {
            for (int j = i + 1; j < soMonTK; j++) {
                if (soLuongTK[j] > soLuongTK[i]) {
                    int tmpSL = soLuongTK[i];
                    soLuongTK[i] = soLuongTK[j];
                    soLuongTK[j] = tmpSL;

                    string tmpTen = tenMonTK[i];
                    tenMonTK[i] = tenMonTK[j];
                    tenMonTK[j] = tmpTen;
                }
            }
        }
        for (int i = 0; i < soMonTK; i++) {
            cout << (i + 1) << ". " << tenMonTK[i] << " (" << soLuongTK[i] << " phan)\n";
        }
    }
};

// ==================== MENU CHINH ====================
void hienThiMenu() {
    cout << "\n===== QUAN LY NHA HANG & BEP =====\n";
    cout << "1. Mo ban va goi mon\n";
    cout << "2. Them / huy mon\n";
    cout << "3. Xem hang doi tung tram bep\n";
    cout << "4. Bao mon xong\n";
    cout << "5. Thanh toan\n";
    cout << "6. Thong ke mon ban chay\n";
    cout << "0. Thoat\n";
}

int main() {
    NhaHang nh(10);
    int chon = -1;

    while (chon != 0) {
        hienThiMenu();
        chon = nhapSoNguyen("Chon chuc nang: ", 0, 6);

        if (chon == 1) nh.chucNangMoBanVaGoiMon();
        else if (chon == 2) nh.chucNangThemHuyMon();
        else if (chon == 3) nh.chucNangXemHangDoi();
        else if (chon == 4) nh.chucNangBaoMonXong();
        else if (chon == 5) nh.chucNangThanhToan();
        else if (chon == 6) nh.chucNangThongKe();
        else if (chon == 0) cout << "Thoat chuong trinh!\n";
    }

    return 0;
}