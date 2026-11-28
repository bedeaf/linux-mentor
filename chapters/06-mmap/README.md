# 06 — mmap ile değişen şey dosya mı, bellek mi?

Bir dosyayı belleğe eşleyip ilk baytı değiştirelim. Dosyayı tekrar okuduğumuzda bu
değişikliği görür müyüz? Eşlemenin private veya shared olması sonucu değiştirir.

## Dene

```sh
make build/06-mmap
./build/06-mmap
```

```text
private_view=Xbc file=abc
shared_view=Ybc file=Ybc
```

![Terminalde mmap deneyi](terminal.png)

## Ne oldu?

Geçici dosyaya `abc` yazıyoruz. Önce `MAP_PRIVATE` ile eşleyip ilk baytı X yapıyoruz.
Bellekte `Xbc` görüyoruz ama `pread()` dosyadan hâlâ `abc` okuyor: bu eşlemedeki
yazma özel bir kopyaya gider, dosyaya geri yazılmaz.

Ardından aynı dosyayı `MAP_SHARED` ile eşleyip ilk baytı Y yapıyoruz.
`msync(MS_SYNC)` çağrısından sonra dosyayı tekrar okuyunca `Ybc` görüyoruz.
Bu kez eşleme dosyayla değişiklik paylaşır.

`pread()` offset'i argüman olarak alır; açık dosyanın ortak okuma konumunu değiştirmez.
Kaynakları küçük scope guard nesneleri temizler: eşleme için `munmap()`, descriptor
için `close()`. Burada yeni bir C++23 kütüphane özelliği öğretmiyoruz; önceki
bölümdeki sahiplik yaklaşımını C++23 derlemesiyle başka bir kaynağa uyguluyoruz.

## Sınır

Dosyadan okunan veri depolama aygıtından fiziksel okuma yapıldığını kanıtlamaz;
page cache devrededir. Bu örnek güç kesintisine dayanıklılık testi değildir.
Dosya eşleme sırasında kısaltılırsa erişim `SIGBUS` üretebilir. Dosya boyutundan
taşan yazmalar yapılmamalıdır; eşleme serbest boyutlu bir dizi değildir.

## Bir değişiklik yap

İkinci eşlemeyi de `MAP_PRIVATE` yap. Dosyadan hangi üç baytı okumayı beklersin?
Sonra `PROT_WRITE` iznini kaldırıp yazmanın neden geçerli olmadığını araştır.

Kontrol: `bash chapters/06-mmap/check.sh`.

Kaynaklar: [mmap(2)](https://man7.org/linux/man-pages/man2/mmap.2.html),
[msync(2)](https://man7.org/linux/man-pages/man2/msync.2.html).
