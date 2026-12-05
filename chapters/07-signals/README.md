# 07 — Bir program düzgün biçimde nasıl kapanır?

Terminalde Ctrl+C'ye basmakla bir servise SIGTERM göndermek farklı olaylar olsa da
ikisini aynı kapanış yoluna bağlayabiliriz. Go'da `signal.NotifyContext` bunu kolaylaştırır.

## Dene

```sh
make build/07-signals
./build/07-signals
# ready satırını gördükten sonra Ctrl+C
```

Başka bir terminalden `kill -TERM <ready satırındaki PID>` de gönderebilirsin.
Otomatik ve tekrarlanabilir sürümü:

```sh
bash chapters/07-signals/check.sh
```

![Terminalde sinyal deneyi](terminal.png)

## Ne oldu?

Program sinyal bildirimini kaydeder, sonra `ready` yazar. `NotifyContext` SIGINT veya
SIGTERM geldiğinde context'i iptal eder. Ana goroutine `ctx.Done()` kanalında bekler;
iptal geldiğinde kapanış yoluna geçer.

Örnekte bu yol iki satır yazıyor. Gerçek serviste yeni işleri kabul etmeyi durdurmak,
devam eden işleri sınırlı süre beklemek ve kaynakları kapatmak gerekir. `defer stop()`
sinyal kaydının kaynaklarını serbest bırakır. Go runtime sinyalleri de yönettiği için
C'deki ham sinyal handler kurallarıyla Go kanalına bildirim almak aynı arayüz değildir.

Test betiği keyfî bir saniye bekleyip sinyal atmaz. `ready` satırını gördükten sonra
SIGTERM yollar; böylece program kayıt yapmadan önce öldürülmez. Çocuğu bekler ve
normal çıkış kodunu da kontrol eder.

## Sınır

SIGKILL yakalanamaz. `kill -9` ile bu kapanış mesajlarını bekleyemezsin.
Burada çalışan bir iş kuyruğu veya gerçek veri flush işlemi yok; kapanış kontrol
akışını gözlüyoruz. "cleanup complete" bu küçük örneğin bitiş mesajıdır.

## Bir değişiklik yap

Programı `kill -KILL` ile sonlandır. Çıkış kodunu ve yazılmayan satırları karşılaştır.
Sonra gerçek bir serviste kapanışa zaman sınırı koymanın neden gerekli olduğunu düşün.

Kaynaklar: [Go os/signal](https://pkg.go.dev/os/signal),
[signal(7)](https://man7.org/linux/man-pages/man7/signal.7.html).
