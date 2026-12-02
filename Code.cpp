#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>

using namespace std;

class NhanVien{
    protected:
        string ten, ngaysinh;
        double luong;
    public:
        NhanVien(string t = "", string n = "") : ten(t), ngaysinh(n) {}
        virtual ~NhanVien(){};
        virtual void Nhap();
        virtual void Xuat();
        virtual double TinhLuong() = 0;
        string GetNgaySinh();
        double GetLuong();
        int GetNamSinh();
};

void NhanVien :: Nhap(){
    cin.ignore();
    cout << "Nhập họ tên nhân viên: "; getline(cin, ten);
    cout << "Nhập ngày tháng năm sinh dd/mm/yy: "; getline(cin, ngaysinh);
}

void NhanVien :: Xuat(){
    cout << ten << "   " << ngaysinh << "   " << fixed << setprecision(0) << luong << endl;
}

string NhanVien :: GetNgaySinh(){
    return ngaysinh;
}

double NhanVien :: GetLuong(){
    return luong;
}

int NhanVien :: GetNamSinh(){
    if (ngaysinh.length() >= 10){
        return stoi(ngaysinh.substr(6, 4));
    }
    return 0;
}

//-----------------------------------------------------------------//
//-----------------------------------------------------------------//
class VanPhong : public NhanVien{
    protected:
        int SoNgayLam;
    public:
        void Nhap() override;
        void Xuat() override;
        double TinhLuong() override;
};

void VanPhong :: Nhap(){
    NhanVien::Nhap();
    cout << "Nhập số ngày làm việc của nhân viên: ";
    cin >> SoNgayLam;
    luong = TinhLuong(); // ghi ở đây để khi nhập số ngày làm là nó update lương luôn
}

void VanPhong :: Xuat(){
    cout << "[Văn phòng: ] ";
    NhanVien :: Xuat();
}

double VanPhong :: TinhLuong(){
    return SoNgayLam * 100000;
}

//-----------------------------------------------------------------//
//-----------------------------------------------------------------//
class SanXuat : public NhanVien{
    protected:
        double LuongBasic;
        int SoSanPham;
    public:
        void Nhap() override;
        void Xuat() override;
        double TinhLuong() override;
};

void SanXuat :: Nhap(){
    NhanVien :: Nhap();
    cout << "Nhập lương cơ bản: "; cin >> LuongBasic;
    cout << "Nhập số lượng sản phẩm đã làm: "; cin >> SoSanPham;
    luong = TinhLuong();
}

void SanXuat :: Xuat(){
    cout << "[Sản xuất: ]";
    NhanVien :: Xuat();
}

double SanXuat :: TinhLuong(){
    return LuongBasic + (SoSanPham * 5000);
}

//-----------------------------------------------------------------//
//-----------------------------------------------------------------//
class ListNhanVien{
    protected:
        vector<NhanVien*> ds;
    public:
        ~ListNhanVien();
        void Nhap();
        void Xuat();
        NhanVien* SXLuongThapNhat();
        NhanVien* VPTuoiCaoNhat();
        double TongLuongTra();
        void DSLuongGiamDan();
};

ListNhanVien :: ~ListNhanVien(){
    for (auto nv : ds){
        delete nv;
    }
    ds.clear();
}

void ListNhanVien :: Nhap(){
    int n, choose;
    cout << "Nhập vào số nhân viên trong công ty: "; cin >> n;
    for (int i = 0; i < n; i++){
        cout << "Nhập vào lựa chọn nhân viên của bạn (1.Văn phòng <> 2.Sản xuất): "; cin >> choose;
        
        NhanVien* nv = nullptr;
        if (choose == 1){ nv = new VanPhong(); }
        else if (choose == 2){ nv = new SanXuat(); }

        if (nv != nullptr){
            nv->Nhap();
            ds.push_back(nv);
        }
    }
}

void ListNhanVien :: Xuat(){
    for (auto nv : ds){
        nv->Xuat();
    }
}

double ListNhanVien :: TongLuongTra(){
    double tong = 0;
    for (auto nv : ds){
        tong += nv->GetLuong();
    }
    return tong;
}

NhanVien* ListNhanVien :: SXLuongThapNhat(){
    NhanVien* res = nullptr;
    for (auto nv : ds){
        if (dynamic_cast<SanXuat*>(nv) != nullptr){
            if (res == nullptr || nv->GetLuong() < res->GetLuong()){
                res = nv;
            }
        }
    }
    return res;
}

NhanVien* ListNhanVien :: VPTuoiCaoNhat(){
    NhanVien* res = nullptr;
    for (auto nv : ds){
        if (dynamic_cast<VanPhong*>(nv) != nullptr){
            if (res == nullptr || nv->GetNamSinh() < res->GetNamSinh()){
                res = nv;
            }
        }
    }
    return res;
}

void ListNhanVien :: DSLuongGiamDan(){
    vector<NhanVien*> copy = this->ds;
    sort(copy.begin(), copy.end(), [](NhanVien* a, NhanVien* b){
        return a->GetLuong() > b->GetLuong();
    });
    for (auto nv : copy){
        nv->Xuat();
    }
}

//-----------------------------------------------------------------//
//-----------------------------------------------------------------//
int main(){

    ListNhanVien Company;
    Company.Nhap();
    
    /*
    // 1. Tổng lương phải trả
    cout << "Tổng lương công ty phải trả cho nhân viên: " 
    << fixed << setprecision(0) << Company.TongLuongTra() << "VND";
    */

    /*
    // 2. Nhân viên văn sản xuất có lương thấp nhất
    NhanVien* SX = Company.SXLuongThapNhat();
    if (SX != nullptr){
        cout << "Nhân viên sản xuất có lương thấp nhất: ";
        SX->Xuat();
    }else cout << "Không có nhân viên sản xuất nào trong danh sách.";
    */

    // 3. Nhân viên văn phòng có tuổi cao nhất
    NhanVien* VP = Company.VPTuoiCaoNhat();
    if (VP != nullptr){
        cout << "Nhân viên văn phòng có tuổi cao nhất: ";
        VP->Xuat();
    }else cout << "Không có nhân viên văn phòng nào.";

    return 0;
}