# 04 — Pipe okuması ne zaman biter?

Bir süreç yazıyor, diğeri okuyor. Yazılan veri bitince `read()` hemen sıfır mı döner?
Hayır: yazma ucu hâlâ açıksa okuma yeni veri bekleyebilir.

## Dene

```sh
make build/04-pipe
./build/04-pipe
```

```text
received=hello pipe bytes=10 eof=yes
```

![Terminalde pipe deneyi](terminal.png)

## Ne oldu?

`pipe()` bir okuma ve bir yazma descriptor'ı verir. Ardından `fork()` çağrısı yapılınca
iki süreç de bu descriptor'ları miras alır. Çocuk okumayacağı ucu, ebeveyn yazmayacağı
ucu kapatır. Gereksiz uçları kapatmak bu programın çalışması için gereklidir.

Çocuk on bayt yazar. Ebeveyn üç baytlık bir tamponla tekrar tekrar okur. Böylece tek
bir `write()` çağrısının tek `read()` çağrısına karşılık gelmediğini görebiliriz.
Pipe bir bayt akışıdır; uygulama mesaj sınırlarını kendi belirler.

Tampon boşaldığında ve **bütün** yazma uçları kapandığında `read()` sıfır döner.
Ebeveynin kullanmadığı yazma ucu açık kalsaydı EOF gelmezdi. Bu, shell pipeline
yazarken de karşımıza çıkan klasik bir asılı kalma nedenidir.

Kod `EINTR` durumunda yeniden dener, kısmi yazmaları tamamlar ve çocuğu `waitpid()` ile toplar.

## Sınır

Bu tek yazıcılı, küçük ve bloklayan bir örnek. Pipe kapasitesi sınırlıdır;
çok veri yazan bir süreç okuyucu yetişmezse bloklanabilir. Burada throughput veya
çok yazıcılı mesaj bütünlüğü ölçülmüyor.

## Bir değişiklik yap

Ebeveyn tarafındaki `close(p[1])` satırını geçici olarak kaldırıp
`timeout 2 ./build/04-pipe` çalıştır. Neden süre doluyor? Satırı geri koy.

Kontrol: `bash chapters/04-pipe/check.sh`.

Kaynaklar: [pipe(7)](https://man7.org/linux/man-pages/man7/pipe.7.html),
[read(2)](https://man7.org/linux/man-pages/man2/read.2.html).
