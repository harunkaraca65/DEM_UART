# STM32 FreeRTOS UART Görev Algoritması
# STM32 FreeRTOS UART Task Algorithm

---

## 🇹🇷 Türkçe

Bu STM32 uygulaması, FreeRTOS kullanarak UART iletişimini yönetir.
Sistem, donanım ve iki ana görev (RX ve TX) ile başlar.
Veri alımı (RX) için kesme (interrupt) tabanlı bir yapı kullanılır.
UART'tan bir bayt geldiğinde, bu bayt bir kesme rutini tarafından alınır.
Kesme, baytı genel bir değişkene (bayrak) kaydeder ve hemen yeni veri için hazır hale gelir.
Yüksek öncelikli RX görevi, bu genel bayrağı sürekli olarak kontrol eder.
Yeni bir bayt algılandığında, bunu yerel bir tampona ekler.
Bu işlem, bir mesaj sonu karakteri (yeni satır) gelene kadar devam eder.
Mesaj tamamlandığında, RX görevi bir "veri alındı" LED'ini yakıp söndürür.
Tamamlanan mesaj, hata ayıklama (debug) portuna (ikincil UART) yönlendirilir.
Daha düşük öncelikli TX görevi ise bir butonu dinler.
Butona basıldığında, TX görevi "veri gönderildi" LED'ini yakar.
Ardından, UART üzerinden önceden tanımlanmış bir mesajı gönderir.
Gönderim tamamlandıktan sonra LED'i söndürür ve butonun bırakılmasını bekler.

---

## 🇬🇧 English

This STM32 application manages UART communication using FreeRTOS.
The system initializes hardware and two main tasks (RX and TX).
An interrupt-based structure is used for data reception (RX).
When a byte arrives from the UART, it is captured by an interrupt routine.
The interrupt saves the byte to a global variable (flag) and immediately prepares for new data.
The high-priority RX task continuously polls this global flag.
When a new byte is detected, it appends it to a local buffer.
This process continues until an end-of-message character (newline) arrives.
When the message is complete, the RX task flashes a "data received" LED.
The completed message is routed to the debug port (secondary UART).
The lower-priority TX task, meanwhile, listens for a button press.
When the button is pressed, the TX task illuminates a "data sent" LED.
It then sends a predefined message over the UART.
After transmission, it turns off the LED and waits for the button to be released.