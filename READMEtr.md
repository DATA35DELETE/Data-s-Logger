# Data's Logger

### Hakkında
Bu kütüphane kendi yapmış olduğum Data's Book on C dökümantasyonundaki Log Sistemi sayfasındaki "Loglama Kütüphanesi Yazma" adlı bölüm için yazmış olduğum bir C dili ile yazılmış Log kütüphanesidir.

### Özellikleri
- INFO, DEBUG, TRACE, WARN, ERROR, FATAL Log seviyeleri destekler ve hepsini tek bir fonksiyon ile yazılabilir hale getirir.
- Hem konsola hem de istenilen dosyaya Loglama yapılabilir.
- Konsola Loglandığında seviyeye göre renkli yazdırması.
- Ayrı Thread'ler içerisinde Loglama yapar. Böylelikle ana programın Thread'ini yormaz.
- Asenkron olduğu için platformlar arasında kodlar değişiklik gösterir. Bunun için platfrom bağımsız şeklinde kodlandı.
- Tek bir yapı(dlogger) üzerinden sistem yürütülür.

### Sayfası
[https://data35delete.github.io/Data-s-Book-on-C/Lessons/20%20C%20Log%20Sistemi.html](https://data35delete.github.io/Data-s-Book-on-C/Lessons/20%20C%20Log%20Sistemi.html)