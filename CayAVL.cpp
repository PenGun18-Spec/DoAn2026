#include "CayAVL.h"

// Dua `CayAVL` ve trang thai rong an toan truoc khi them sinh vien.
void khoiTaoCayAVL(CayAVL& cay) {
	cay.goc = nullptr;
	cay.soLuong = 0;
}

// Cap phat va khoi tao 1 nut AVL moi chua ban sao gia tri `sv`.
NutAVL* taoNutAVL(const SinhVien& sv) {
	NutAVL* nut = new NutAVL;
	nut->sv = sv;
	nut->chieuCao = 1;
	nut->size = 1;
	nut->trai = nullptr;
	nut->phai = nullptr;
	return nut;
}

// Lay chieu cao cua nut (nut rong tra ve 0).
int chieuCaoAVL(const NutAVL* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return nut->chieuCao;
}

// Lay so luong nut trong cay con (nut rong tra ve 0).
int kichThuocAVL(const NutAVL* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return nut->size;
}

// He so can bang duong (> 1) nghia la nhanh trai cao hon;
// am (< -1) nghia la nhanh phai cao hon.
int canBangAVL(const NutAVL* nut) {
	if (nut == nullptr) {
		return 0;
	}
	return chieuCaoAVL(nut->trai) - chieuCaoAVL(nut->phai);
}

// Cap nhat dong thoi `chieuCao` va `size` sau khi doi lien ket con hoac xoay cay.
void capNhatThongTinNutAVL(NutAVL* nut) {
	if (nut == nullptr) {
		return;
	}
	int caoTrai = chieuCaoAVL(nut->trai);
	int caoPhai = chieuCaoAVL(nut->phai);
	nut->chieuCao = 1 + (caoTrai > caoPhai ? caoTrai : caoPhai);
	nut->size = 1 + kichThuocAVL(nut->trai) + kichThuocAVL(nut->phai);
}

// Xoay phai quanh `nut`: dua `traiCuaNut` len lam goc moi.
NutAVL* xoayPhaiAVL(NutAVL* nut) {
	NutAVL* traiCuaNut = nut->trai;
	nut->trai = traiCuaNut->phai;
	traiCuaNut->phai = nut;

	capNhatThongTinNutAVL(nut);
	capNhatThongTinNutAVL(traiCuaNut);
	return traiCuaNut;
}

// Xoay trai quanh `nut`: dua `phaiCuaNut` len lam goc moi.
NutAVL* xoayTraiAVL(NutAVL* nut) {
	NutAVL* phaiCuaNut = nut->phai;
	nut->phai = phaiCuaNut->trai;
	phaiCuaNut->trai = nut;

	capNhatThongTinNutAVL(nut);
	capNhatThongTinNutAVL(phaiCuaNut);
	return phaiCuaNut;
}

// Chen sinh vien vao cay con theo khoa `ma` (`wcscmp`):
// - Neu `wcscmp(sv.ma, goc->sv.ma) == 0`: trung ma sinh vien, khong chen (`daThem = false`).
// - Sau khi chen thanh cong, cap nhat `chieuCao` + `size` va can bang 4 truong hop LL, RR, LR, RL.
NutAVL* chenNutAVL(NutAVL* goc, const SinhVien& sv, bool& daThem) {
	if (goc == nullptr) {
		daThem = true;
		return taoNutAVL(sv);
	}

	int soSanh = wcscmp(sv.ma, goc->sv.ma);
	if (soSanh < 0) {
		goc->trai = chenNutAVL(goc->trai, sv, daThem);
	}
	else if (soSanh > 0) {
		goc->phai = chenNutAVL(goc->phai, sv, daThem);
	}
	else {
		daThem = false;
		return goc;
	}

	if (!daThem) {
		return goc;
	}

	capNhatThongTinNutAVL(goc);
	int canBang = canBangAVL(goc);

	// Left-Left (LL)
	if (canBang > 1 && goc->trai != nullptr && wcscmp(sv.ma, goc->trai->sv.ma) < 0) {
		return xoayPhaiAVL(goc);
	}

	// Right-Right (RR)
	if (canBang < -1 && goc->phai != nullptr && wcscmp(sv.ma, goc->phai->sv.ma) > 0) {
		return xoayTraiAVL(goc);
	}

	// Left-Right (LR)
	if (canBang > 1 && goc->trai != nullptr && wcscmp(sv.ma, goc->trai->sv.ma) > 0) {
		goc->trai = xoayTraiAVL(goc->trai);
		return xoayPhaiAVL(goc);
	}

	// Right-Left (RL)
	if (canBang < -1 && goc->phai != nullptr && wcscmp(sv.ma, goc->phai->sv.ma) < 0) {
		goc->phai = xoayPhaiAVL(goc->phai);
		return xoayTraiAVL(goc);
	}

	return goc;
}

// Ham chinh them sinh vien vao `CayAVL` theo `ma` (`wcscmp`).
bool themSinhVienAVL(CayAVL& cay, const SinhVien& sv) {
	if (sv.ma[0] == L'\0') {
		return false;
	}
	bool daThem = false;
	cay.goc = chenNutAVL(cay.goc, sv, daThem);
	if (daThem) {
		cay.soLuong++;
	}
	return daThem;
}

// Tim nut co `ma` nho nhat (di ve ben trai nhat) trong cay con.
NutAVL* timNutNhoNhatAVL(NutAVL* nut) {
	NutAVL* hienTai = nut;
	while (hienTai != nullptr && hienTai->trai != nullptr) {
		hienTai = hienTai->trai;
	}
	return hienTai;
}

// Cap nhat `chieuCao` + `size` va can bang lai 1 nut sau khi xoa.
NutAVL* canBangSauXoaAVL(NutAVL* nut) {
	if (nut == nullptr) {
		return nullptr;
	}

	capNhatThongTinNutAVL(nut);
	int canBang = canBangAVL(nut);

	// Nhanh trai cao hon nhanh phai (LL hoac LR)
	if (canBang > 1) {
		if (canBangAVL(nut->trai) >= 0) {
			return xoayPhaiAVL(nut);
		}
		else {
			nut->trai = xoayTraiAVL(nut->trai);
			return xoayPhaiAVL(nut);
		}
	}

	// Nhanh phai cao hon nhanh trai (RR hoac RL)
	if (canBang < -1) {
		if (canBangAVL(nut->phai) <= 0) {
			return xoayTraiAVL(nut);
		}
		else {
			nut->phai = xoayPhaiAVL(nut->phai);
			return xoayTraiAVL(nut);
		}
	}

	return nut;
}

// Xoa de quy nut co `ma` (`wcscmp`), xu ly 0, 1 va 2 con.
NutAVL* xoaNutAVL(NutAVL* goc, const wchar_t* ma, bool& daXoa) {
	if (goc == nullptr) {
		daXoa = false;
		return nullptr;
	}

	int soSanh = wcscmp(ma, goc->sv.ma);
	if (soSanh < 0) {
		goc->trai = xoaNutAVL(goc->trai, ma, daXoa);
	}
	else if (soSanh > 0) {
		goc->phai = xoaNutAVL(goc->phai, ma, daXoa);
	}
	else {
		daXoa = true;

		// Truong hop 0 con hoac 1 con
		if (goc->trai == nullptr || goc->phai == nullptr) {
			NutAVL* conThayThe = (goc->trai != nullptr) ? goc->trai : goc->phai;
			delete goc;
			return conThayThe;
		}

		// Truong hop 2 con: lay nut nho nhat ben phai
		NutAVL* keNhi = timNutNhoNhatAVL(goc->phai);
		goc->sv = keNhi->sv;
		bool daXoaKeNhi = false;
		goc->phai = xoaNutAVL(goc->phai, keNhi->sv.ma, daXoaKeNhi);
	}

	if (!daXoa) {
		return goc;
	}

	return canBangSauXoaAVL(goc);
}

// Ham chinh xoa sinh vien khoi `CayAVL` theo `ma` (`wcscmp`).
bool xoaSinhVienAVL(CayAVL& cay, const wchar_t* ma) {
	if (cay.goc == nullptr || ma == nullptr || ma[0] == L'\0') {
		return false;
	}

	bool daXoa = false;
	cay.goc = xoaNutAVL(cay.goc, ma, daXoa);
	if (daXoa && cay.soLuong > 0) {
		cay.soLuong--;
	}
	return daXoa;
}




// Tim nut co khoa `ma` (`wcscmp`) tren cay AVL.
NutAVL* timNutAVL(NutAVL* goc, const wchar_t* ma) {
	if (goc == nullptr || ma == nullptr || ma[0] == L'\0') {
		return nullptr;
	}
	int soSanh = wcscmp(ma, goc->sv.ma);
	if (soSanh < 0) {
		return timNutAVL(goc->trai, ma);
	}
	if (soSanh > 0) {
		return timNutAVL(goc->phai, ma);
	}
	return goc;
}

// Sua sinh vien theo `maCu`, cho phep doi `maMoi` nhung khong cho trung voi ma khac da co.
bool suaSinhVienAVL(CayAVL& cay, const wchar_t* maCu, const wchar_t* maMoi, const wchar_t* tenMoi, const wchar_t* lopMoi) {
	if (cay.goc == nullptr || maCu == nullptr || maCu[0] == L'\0' ||
		maMoi == nullptr || maMoi[0] == L'\0' ||
		tenMoi == nullptr || tenMoi[0] == L'\0' ||
		lopMoi == nullptr || lopMoi[0] == L'\0') {
		return false;
	}

	NutAVL* nutCu = timNutAVL(cay.goc, maCu);
	if (nutCu == nullptr) {
		return false;
	}

	// Truong hop 1: Giu nguyen ma SV -> cap nhat truc tiep ten va lop, giu nguyen diem/chuyen can
	if (wcscmp(maCu, maMoi) == 0) {
		wcsncpy_s(nutCu->sv.hoTen, MAX_CHU, tenMoi, _TRUNCATE);
		wcsncpy_s(nutCu->sv.maLop, MAX_CHU, lopMoi, _TRUNCATE);
		return true;
	}

	// Truong hop 2: Doi sang ma moi -> kiem tra trung ma da co tren cay
	if (timNutAVL(cay.goc, maMoi) != nullptr) {
		return false;
	}

	SinhVien svCu = nutCu->sv;
	SinhVien svMoi = svCu;
	wcsncpy_s(svMoi.ma, MAX_CHU, maMoi, _TRUNCATE);
	wcsncpy_s(svMoi.hoTen, MAX_CHU, tenMoi, _TRUNCATE);
	wcsncpy_s(svMoi.maLop, MAX_CHU, lopMoi, _TRUNCATE);

	if (!xoaSinhVienAVL(cay, maCu)) {
		return false;
	}

	if (!themSinhVienAVL(cay, svMoi)) {
		themSinhVienAVL(cay, svCu);
		return false;
	}

	return true;
}

// Tim kiem nhi phan theo khoa MSSV, do cay duoc sap xep theo MSSV.
const SinhVien* timSinhVienAVL(const CayAVL& cay, const wchar_t* ma) {
	if (ma == nullptr || ma[0] == L'\0') {
		return nullptr;
	}

	NutAVL* nut = cay.goc;
	while (nut != nullptr) {
		int soSanh = wcscmp(ma, nut->sv.ma);
		if (soSanh == 0) {
			return &nut->sv;
		}
		nut = soSanh < 0 ? nut->trai : nut->phai;
	}
	return nullptr;
}

// Giai phong theo thu tu hau thu tu (trai -> phai -> goc).
void giaiPhongNutAVL(NutAVL* goc) {
	if (goc == nullptr) {
		return;
	}
	giaiPhongNutAVL(goc->trai);
	giaiPhongNutAVL(goc->phai);
	delete goc;
}

void giaiPhongCayAVL(CayAVL& cay) {
	giaiPhongNutAVL(cay.goc);
	cay.goc = nullptr;
	cay.soLuong = 0;
}
