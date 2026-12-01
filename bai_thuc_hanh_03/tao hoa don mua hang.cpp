#include<iostream>
#include<string>
using namespace std;
class HoaDon;

class NguoiBan{
		string HoTen;
		int MaNguoiBan;
		string DiaChi;
		int MaSoThue;
	public:
		NguoiBan();
		void nhap();
		void in();
		friend class HoaDon;
};

NguoiBan::NguoiBan(){
	MaNguoiBan = 0;
	HoTen = "";
	DiaChi = "";
	MaSoThue = 0;
}
void NguoiBan::nhap(){
	cout<<"Nhap vao ho ten: ";
	getline(cin >> ws, HoTen);
	cout<<"Nhap vao ma nguoi ban: "; cin >> MaNguoiBan;
	cout<<"Nhap vao dia chi: ";
	getline(cin >> ws, DiaChi);
	cout<<"Nhap vao ma so thue: "; cin >> MaSoThue;
}
void NguoiBan::in(){
	cout<<"Ho ten nguoi ban: " << HoTen;
	cout<<" | Ma nguoi ban: " << MaNguoiBan;
	cout<<" | Dia chi nguoi ban: " << DiaChi;
	cout<<" | Ma so thue nguoi ban: " << MaSoThue << endl;
}

class NguoiMua{
		string HoTen;
		int MaNguoiMua;
		string DiaChi;
		int SoDienThoai;
	public:
		NguoiMua();
		void nhap();
		void in();
	friend class HoaDon;
};
NguoiMua::NguoiMua(){
	MaNguoiMua = 0;
	HoTen = "";
	DiaChi = "";
	SoDienThoai = 0;
}
void NguoiMua::nhap(){
	cout<<"Nhap vao ho ten: ";
	getline(cin >> ws, HoTen);
	cout<<"Nhap vao ma nguoi mua: "; cin >> MaNguoiMua;
	cout<<"Nhap vao dia chi: ";
	getline(cin >> ws, DiaChi);
	cout<<"Nhap vao so dien thoai: "; cin >> SoDienThoai;
}
void NguoiMua::in(){
	cout<<"Ho ten nguoi mua: " << HoTen;
	cout<<" | Ma nguoi mua: "<< MaNguoiMua;
	cout<<" | Dia chi nguoi mua: " << DiaChi;
	cout<<" | So dien thoai nguoi mua: " << SoDienThoai << endl;
}

class MatHang{
		string TenHang;
		int SoLuong;
		double DonGia;
		string DonViTinh;
	public:
		MatHang();
		void nhap();
		void in();
		float ThanhTien(){
			return SoLuong * DonGia;
		}
	friend class HoaDon;
};
MatHang::MatHang(){
	TenHang = "";
	SoLuong = 0;
	DonGia = 0.0;
	DonViTinh = "";
}
void MatHang::nhap(){
	cout<<"Nhap vao ten mat hang: ";
	getline(cin >> ws, TenHang);
	cout<<"Nhap vao so luong: "; cin >> SoLuong;
	cout<<"Nhap vao don gia: "; cin >> DonGia;
	cout<<"Nhap vao don vi tinh: ";
	getline(cin >> ws, DonViTinh);
}
void MatHang::in(){
	cout<<"Ten mat hang: " << TenHang;
	cout<<" | So luong: " << SoLuong;
	cout<<" | Don gia: " << DonGia;
	cout<<" | Don vi tinh: " << DonViTinh;
	cout<<" | Thanh tien: " << ThanhTien() << endl;
}

class HoaDon{
		NguoiBan x;
		NguoiMua y;
		int SoLoaiHang;
		MatHang *a;
	public:
		HoaDon();
		void nhap();
		void in();
		double TongTien();
		void sapxep();
		void timkiem(string TenCanTim);
};
HoaDon::HoaDon(){
	SoLoaiHang = 0;
	a = NULL;
}
double HoaDon::TongTien() {
    double tong = 0;
    for (int i = 0; i < SoLoaiHang; i++) {
        tong += a[i].ThanhTien();
    }
    return tong;
}
void HoaDon::sapxep() {
    for (int i = 0; i < SoLoaiHang - 1; i++) {
        for (int j = i + 1; j < SoLoaiHang; j++) {
            if (a[i].TenHang > a[j].TenHang) {
                MatHang temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }
}
void HoaDon::timkiem(string TenCanTim) {
    bool timthay = false;
    cout << "\n========== KET QUA TIM KIEM ==========\n";
    cout << "Tim kiem mat hang: \"" << TenCanTim << "\"\n";
    
    for (int i = 0; i < SoLoaiHang; i++) {
        if (a[i].TenHang == TenCanTim) {
            cout << "SP " << i + 1 << ": ";
            a[i].in();
            timthay = true;
        }
    }
    
    if (!timthay) {
        cout << "-> Khong tim thay mat hang nao co ten \"" << TenCanTim << "\" trong hoa don.\n";
    }
}
void HoaDon::nhap(){
	cout << "THONG TIN NGUOI BAN\n";
	x.nhap();
	cout << "\nTHONG TIN NGUOI MUA\n";
	y.nhap();
	cout << "\nSO LOAI MAT HANG: ";  cin >> SoLoaiHang;
	if (SoLoaiHang > 0) {
        a = new MatHang[SoLoaiHang];
        for (int i = 0; i < SoLoaiHang; i++) {
            cout << "\nNhap mat hang thu " << i + 1 << ":\n";
            a[i].nhap();
        }
    }
}
void HoaDon::in(){
	cout << "\n============== HOA DON ===============\n";
	cout <<"THONG TIN NGUOI BAN:\n";
	x.in();
	cout <<"\nTHONG TIN NGUOI MUA:\n";
	y.in();
	cout << "\nDANH SACH MAT HANG:\n";
	for(int i=0; i < SoLoaiHang; i++){		
		cout << "SP " << i + 1 << ": ";
		a[i].in();
	}
	cout<<"Tong tien hoa don: " << TongTien() << " VND\n" << endl;
}
int main(){
	HoaDon hd;
    hd.nhap();
    hd.sapxep();
    hd.in();
    string TenCanTim;
    cout << "\nNhap ten mat hang can tim: ";
    getline(cin >> ws, TenCanTim);
    hd.timkiem(TenCanTim);
    return 0;
}
