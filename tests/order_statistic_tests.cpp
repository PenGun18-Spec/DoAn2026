#include "functions.h"
#include "CayAVL.h"

#include <cassert>
#include <cwchar>

static SinhVien TaoSinhVien(const wchar_t* ma, double diem) {
    SinhVien sv{};
    wcscpy_s(sv.ma, ma);
    sv.diem = diem;
    return sv;
}

static void KiemTraThuTuVaDongDiem() {
    CayAVL cay{};
    KhoiTaoCay(&cay);

    SinhVien svB = TaoSinhVien(L"B", 9.0);
    SinhVien svA = TaoSinhVien(L"A", 9.0);
    SinhVien svE = TaoSinhVien(L"E", 7.0);
    SinhVien svD = TaoSinhVien(L"D", 10.0);
    SinhVien svC = TaoSinhVien(L"C", 8.0);
    assert(ThemCay(&cay, &svB));
    assert(ThemCay(&cay, &svA));
    assert(ThemCay(&cay, &svE));
    assert(ThemCay(&cay, &svD));
    assert(ThemCay(&cay, &svC));
    assert(!ThemCay(&cay, &svA));

    assert(Rank(&cay, &svD) == 1);
    assert(Rank(&cay, &svA) == 2);
    assert(Rank(&cay, &svB) == 3);
    assert(Rank(&cay, &svC) == 4);
    assert(Rank(&cay, &svE) == 5);
    for (int k = 1; k <= 5; ++k) {
        NutAVL* nut = Select(&cay, k);
        assert(nut != nullptr);
        assert(Rank(&cay, &nut->sv) == k);
    }
    assert(Select(&cay, 0) == nullptr);
    assert(Select(&cay, 6) == nullptr);

    XoaToanBoCay(&cay);
    assert(cay.soLuong == 0);
}

static void KiemTraCapNhatXoa() {
    CayAVL cay{};
    KhoiTaoCay(&cay);
    SinhVien svA = TaoSinhVien(L"A", 8.0);
    SinhVien svB = TaoSinhVien(L"B", 7.0);
    SinhVien svMoi = TaoSinhVien(L"B", 10.0);
    assert(ThemCay(&cay, &svA));
    assert(ThemCay(&cay, &svB));

    assert(CapNhatCay(&cay, &svB, &svMoi));
    assert(Rank(&cay, &svMoi) == 1);
    assert(Rank(&cay, &svB) == 0);
    assert(XoaCayTheoSinhVien(&cay, &svMoi));
    assert(cay.soLuong == 1);
    assert(Rank(&cay, &svA) == 1);

    XoaToanBoCay(&cay);
}

static void KiemTraCapNhatCoIndexMa() {
    CayAVL cayXepHang{};
    CayAVL cayTheoMa{};
    KhoiTaoCay(&cayXepHang);
    khoiTaoCayAVL(cayTheoMa);

    SinhVien svCu = TaoSinhVien(L"SV01", 6.0);
    SinhVien svMoi = TaoSinhVien(L"SV01", 9.5);
    assert(themSinhVienAVL(cayTheoMa, svCu));
    assert(ThemCayTheoMa(&cayXepHang, &cayTheoMa, &svCu));
    assert(CapNhatCayTheoMa(&cayXepHang, &cayTheoMa, &svCu, &svMoi));
    assert(Rank(&cayXepHang, &svMoi) == 1);
    assert(cayXepHang.soLuong == 1);

    giaiPhongCayAVL(cayTheoMa);
    XoaToanBoCay(&cayXepHang);
}

int main() {
    KiemTraThuTuVaDongDiem();
    KiemTraCapNhatXoa();
    KiemTraCapNhatCoIndexMa();
    return 0;
}
