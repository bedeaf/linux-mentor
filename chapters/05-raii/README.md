# 05 — Dosyayı kapatmayı unutmasak?

Her dönüş yoluna bir `close()` yazmak kolayca hata çıkarır. Kaynağın ömrünü bir C++
nesnesinin ömrüne bağlarsak kapanışı tek yerde yönetebiliriz.

## Dene

```sh
make build/05-raii
./build/05-raii
```

```text
inside=open fd=3
after=closed
```

Descriptor numarası farklı olabilir.

![Terminalde RAII deneyi](terminal.png)

## Ne oldu?

`unique_fd` bir descriptor'ın tek sahibidir. Kopyalama kapalıdır: aynı descriptor'ı
iki nesne kapatmasın. Move işlemi sahipliği taşır ve eski nesnenin descriptor'ını -1
yapar. Destructor yalnızca geçerli descriptor'ı kapatır. Buna RAII denir.

`open_null()` C++23'ün `std::expected` türünü döndürür: ya sahiplik nesnesi ya da
bir `std::error_code`. Başarı ve hata aynı dönüş değerinde açıkça temsil edilir.
Bu nedenle yalnızca C++23 bayrağı değil, `std::expected` destekleyen standart
kütüphane de gerekir; örnek GCC/G++ 14 ile kontrol edildi.

İç blokta `fcntl(F_GETFD)` descriptor'ın açık olduğunu doğrular. Blok bittiğinde
destructor çalışır. Yeniden kontrol ettiğimizde `EBADF` alırız: descriptor artık geçersizdir.

## Sınır

Bu örnekte arada yeni descriptor açılmadığı için sayıyı yeniden kontrol etmek anlamlıdır.
Gerçek çok thread'li uygulamada aynı sayı başka bir açılışta yeniden kullanılabilir.
Destructor `close()` hatasını raporlamıyor. Kritik dosya yazımlarında ayrıca açık
kapanış/flush stratejisi gerekir; Linux'ta başarısız `close()` çağrısını körlemesine
tekrarlamak da yeniden kullanılan descriptor'ı kapatabilir.

## Bir değişiklik yap

`unique_fd copy = owner;` satırını ekleyip derle. Derleyici neden izin vermiyor?
Sonra onu `std::move(owner)` ile değiştir ve eski sahibin değerini incele.

Kontrol: `bash chapters/05-raii/check.sh`.

Kaynaklar: [close(2)](https://man7.org/linux/man-pages/man2/close.2.html),
[C++ expected taslağı](https://eel.is/c++draft/expected).
