# 08 — Aynı makinedeki iki uç nasıl konuşur?

İletişim için her zaman TCP portu açmak gerekmiyor. Unix domain socket, aynı
makinedeki uçları dosya sistemi yoluyla adreslememizi sağlar.

## Dene

```sh
make build/08-unix-socket
./build/08-unix-socket
```

```text
reply=HELLO LINUX
```

![Terminalde Unix socket deneyi](terminal.png)

## Ne oldu?

Program kendisine özel geçici klasörde `echo.sock` oluşturur. Bir goroutine sunucu
ucunda bağlantı bekler; istemci bu yola bağlanıp `hello linux` satırını gönderir.
Sunucu satırı büyük harfe çevirip geri yollar.

İki uç bu küçük deneyde aynı süreçtedir. Socket arayüzü aynı makinedeki ayrı süreçler
arasında da kullanılabilir; sıradaki alıştırma tam olarak bu ayrımı yapıyor.
Goroutine'ler arasındaki `done` kanalı ise sunucu hatasını ana akışa iletir;
taşınan mesajın kendisi kanaldan değil socket'ten geçer.

Bu bir stream socket'tir. `ReadString('\n')` ile satır sonunu mesaj sınırı olarak
seçtik; işletim sistemi bize uygulama mesajlarının sınırını sağlamaz.
Accept, okuma ve yazmada deadline bulunur, böylece beklenmeyen durumda sonsuza kadar
beklemeyiz. Listener ve bağlantılar kapanır, geçici klasör kaldırılır.

## Sınır

Tek bağlantı ve sabit kısa mesaj işliyoruz. Gerçek bir serviste mesaj uzunluğu sınırı,
eşzamanlı istemciler, yetkilendirme ve kapanış stratejisi gerekir.
`ReadString` sınırsız büyüyen dış girdiler için tek başına uygun bir protokol sınırı değildir.
Socket dosyası sıradan bir metin dosyası gibi okunmaz; bağlantı kurmak gerekir.

## Bir değişiklik yap

Sunucu ve istemciyi iki komuta ayır. Socket yolunu argüman yap. İstemci satır sonunu
göndermezse ne olur? Deadline kaldırılırsa aynı durumda ne değişir?

Kontrol: `bash chapters/08-unix-socket/check.sh`.

Kaynaklar: [unix(7)](https://man7.org/linux/man-pages/man7/unix.7.html),
[Go net](https://pkg.go.dev/net).
