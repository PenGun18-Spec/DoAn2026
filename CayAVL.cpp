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


// Tim nut co gia tri `ma` nho nhat (di sang trai het muc).
NutAVL* timNutNhoNhatAVL(NutAVL* nut) {
	NutAVL* hienTai = nut;
	while (hienTai != nullptr && hienTai->trai != nullptr) {
		hienTai = hienTai->trai;
	}
	return hienTai;
}

// Cap nhat `chieuCao` + `size` va xu ly 4 truong hop mat can bang sau khi xoa.
NutAVL* canBangSauXoaAVL(NutAVL* nut) {
	if (nut == nullptr) {
		return nullptr;
	}

	capNhatThongTinNutAVL(nut);
	int canBang = canBangAVL(nut);

	// Lech trai (LL hoac LR)
	if (canBang > 1) {
		if (canBangAVL(nut->trai) >= 0) {
			return xoayPhaiAVL(nut);
		}
		nut->trai = xoayTraiAVL(nut->trai);
		return xoayPhaiAVL(nut);
	}

	// Lech phai (RR hoac RL)
	if (canBang < -1) {
		if (canBangAVL(nut->phai) <= 0) {
			return xoayTraiAVL(nut);
		}
		nut->phai = xoayPhaiAVL(nut->phai);
		return xoayTraiAVL(nut);
	}

	return nut;
}

// Xoa nut co khoa `ma` (`wcscmp`) tren cay con:
// - 0 con: giai phong va tra ve nullptr.
// - 1 con: tra ve nut con thay the va giai phong nut hien tai.
// - 2 con: lay nut nho nhat ben phai lam the mang, chep `sv` sang va xoa nut do.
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

		if (goc->trai == nullptr || goc->phai == nullptr) {
			NutAVL* conThayThe = (goc->trai != nullptr) ? goc->trai : goc->phai;
			delete goc;
			return conThayThe;
		}

		NutAVL* nutTheMang = timNutNhoNhatAVL(goc->phai);
		goc->sv = nutTheMang->sv;
		bool daXoaTheMang = false;
		goc->phai = xoaNutAVL(goc->phai, nutTheMang->sv.ma, daXoaTheMang);
	}

	if (!daXoa) {
		return goc;
	}

	return canBangSauXoaAVL(goc);
}

// Ham chinh xoa sinh vien khoi `CayAVL` theo `ma` (`wcscmp`).
bool xoaSinhVienAVL(CayAVL& cay, const wchar_t* ma) {
	if (ma == nullptr || ma[0] == L'\0' || cay.goc == nullptr) {
		return false;
	}
	bool daXoa = false;
	cay.goc = xoaNutAVL(cay.goc, ma, daXoa);
	if (daXoa && cay.soLuong > 0) {
		cay.soLuong--;
	}
	return daXoa;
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