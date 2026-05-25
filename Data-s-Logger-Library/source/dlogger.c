#include <stdio.h>
#include <time.h>
#include <string.h>
// Kütüphaneler

#ifdef WIN32 // Windows'a isek

#include <windows.h>

#else // Değil isek

#include <pthread.h>

#endif

#include "dlogger.h" // Ana başlık dosyası

void dlogger_init(dlogger* dlggr ,int logOf, char* logFileName){ // Ana yapıyı başlatma fonksiyonu

    if (logOf == logOfConsole) // Eğer konsola Loglama olucaksa
    {
        dlggr->logEntry = logOfConsole; // Konsola Loglancağını belirt
        memset(dlggr->logFileName, 0, strlen(dlggr->logFileName)); // logFileName boşalt
    }
    else // Bir dosyaya Loglanacaksa
    {
        dlggr->logEntry = logOfFile; // Dosyaya Loglanacağını belirt
        strcpy(dlggr->logFileName, logFileName); // logFileName Loglanacak olan dosyanın ismini ayarla
    }

    if (dlggr->logEntry == logOfFile) // Eğer dsoyaya loglanacaksa
    {
        fclose(fopen(logFileName, "w")); // Dsoyayı açma moduna aç ve kapat
    }
 }

#ifdef WIN32 // Windows'da isek

DWORD WINAPI dlogger_log_info_thread(LPVOID fileNameMsgFormat) // Ayrı Thread'e çalışıcak olan fonksiyon
{
    const time_t crrctTime = time(0); // Güncel zamanı al
    char* crrctTimeStr = ctime(&crrctTime); // Güncel zamanı Char dizesine çevir
    for (size_t i = 0; i < strlen(crrctTimeStr); i++) // Char dizesine verirken gelen gereksiz \n karakterini sil
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char* fileNameMsgFormat2 = fileNameMsgFormat; // dlogger_log_info'dan gelen formatı bir değişkene ata

    short int avabialeFileName = 1; // formatı ayrımak için bir koşul belirle. 1 ise filename yaz, 0 ise msg'e yaz

    char filename[102400]; // Yazılacak olan dosyaynın ismi. Eğer konsola yazılacak ise boş kalıcaktır
    char msg[102400]; // Yazılacak olan mesaj

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++) // Formatı ayırmak için For döngüsü ile parçaları ayırıyoruz
    {
        if (fileNameMsgFormat2[i] == '|') // Eğer karakter | ise
            avabialeFileName = 0; // 0 yap ki gire kalan kısım filename yazılmasın ve msg kısmına geçsin. Eğer konsola yazılacak ise format gereği ilk karakter | olduğundan filename'e yazılmadan direk msg kısmına geçer
        if (avabialeFileName) // avabialeFileName 1 ise
            filename[strlen(filename)] = fileNameMsgFormat2[i]; // Gelen karakteri filename'deki uygun karaktere yerleştir
        else // 0 ise
            if (fileNameMsgFormat2[i] != '|') // | karateri hariç
                msg[strlen(msg)] = fileNameMsgFormat2[i]; // Gelen karateri msg'deki uygun karaktere yerleştir
    }

    if (filename[0] == '\0') // Eğer filename ilk karateri Null ise ki ilk karater Null ise filename tamamiyle boş demektir
    {
        printf("%s [%s] %s\n", crrctTimeStr, "INFO", msg); // Log formatını konosla yazdır
    }
    else // Eğer değilse
    {
        FILE *log = fopen(filename, "a"); // log dosyasını ekleme modunda aç
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "INFO", msg); // Formatı dosyaya yaz

        fclose(log); // dosyayı kapat
    }
    
    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0'); // Bellek sızıntısı yaşanmasın diye fileNameMsgFormat2'deki tüm karakterleri Null yapıyoruz
}

#else
// Ayrı Thread'e çalışıcak olan fonksiyon. Linux için
void* dlogger_log_info_thread(void* fileNameMsgFormat){

    const time_t crrctTime = time(0);
    char *crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char fileNameMsgFormat2[102400];

    snprintf(fileNameMsgFormat2, 102400, "%s", fileNameMsgFormat);

    short int avabialeFileName = 1;

    char filename[102400] = "";
    char msg[102400] = "";

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("%s [%s] %s\n", crrctTimeStr, "INFO", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "INFO", msg);

        fclose(log);
    }

    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}
#endif
// Info seviyesi için fonksiyon
int dlogger_log_info(dlogger* dlggr ,char *msg){

    char fileNameMsgFormat[102400]; // Format için değişken oluştur

    if (dlggr->logFileName[0] != '\0') // Gelen yapının logFileName'i boş değil ise
    {
        strcat(fileNameMsgFormat, dlggr->logFileName); // İlk olarak logFileName'i yazdır
        strcat(fileNameMsgFormat, "|"); // Format için ayırıcı olan | karakterini yazdır
        strcat(fileNameMsgFormat, msg); // Mesajı yazdır
    }
    else // Boş ise
    {
        strcat(fileNameMsgFormat, "|"); // Ayrıcı karakteri yazdır
        strcat(fileNameMsgFormat, msg); // Mesajı yazdır
    }
#ifdef WIN32 // Windows'a isek
    DWORD threadId; // Thread için Id
    HANDLE threadHandle = CreateThread(NULL, 0, dlogger_log_info_thread,(LPVOID)(fileNameMsgFormat), 0, &threadId); // Thread'i oluşturur
    if (threadHandle == NULL) // Eğer başarısız olursa
    {
        printf("[DLOGGER] DLOGGER ERROR: LOG DEBUG BASARISIZ!\n"); // Hata mesajı
 
        return -1; // Hata kodu
    }

    CloseHandle(threadHandle); // Thread açıcıyı kapat
#else

    pthread_t pt1; // Thread'in değişkenini oluştur

    pthread_create(&pt1, NULL, dlogger_log_info_thread, fileNameMsgFormat); // Thread'i oluştur

#endif
    
    return 0; // Tüm işlemler başarılı ise 0 döndürerek fonksiyonun başarılı olduğunu söyler
}

// Diğer fonksiyonlar, diğer seviyeler için optimize edilmiştir. Genel mantık aynı sadece seviyeler ve renkleri farklıdır

#ifdef WIN32

DWORD WINAPI dlogger_log_debug_thread(LPVOID fileNameMsgFormat)
{
    const time_t crrctTime = time(0);
    char* crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char* fileNameMsgFormat2 = fileNameMsgFormat;

    short int avabialeFileName = 1;

    char filename[102400];
    char msg[102400];

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[32m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "DEBUG", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "DEBUG", msg);

        fclose(log);
    }
    
    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}

#else
void* dlogger_log_debug_thread(void* fileNameMsgFormat){

    const time_t crrctTime = time(0);
    char *crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char fileNameMsgFormat2[102400];

    snprintf(fileNameMsgFormat2, 102400, "%s", fileNameMsgFormat);

    short int avabialeFileName = 1;

    char filename[102400] = "";
    char msg[102400] = "";

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[32m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "DEBUG", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "DEBUG", msg);

        fclose(log);
    }

    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}
#endif
int dlogger_log_debug(dlogger* dlggr ,char *msg){
    char fileNameMsgFormat[102400];

    if (dlggr->logFileName[0] != '\0')
    {
        strcat(fileNameMsgFormat, dlggr->logFileName);
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
    else
    {
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
#ifdef WIN32
    DWORD threadId;
    HANDLE threadHandle = CreateThread(NULL, 0, dlogger_log_debug_thread,(LPVOID)(fileNameMsgFormat), 0, &threadId);
    if (threadHandle == NULL)
    {
        printf("[DLOGGER] DLOGGER ERROR: LOG INFO BASARISIZ!\n");
 
        return -1;
    }

    CloseHandle(threadHandle);
#else

    pthread_t pt1;

    pthread_create(&pt1, NULL, dlogger_log_debug_thread, fileNameMsgFormat);

#endif
    
    return 0;
}

#ifdef WIN32

DWORD WINAPI dlogger_log_trace_thread(LPVOID fileNameMsgFormat)
{
    const time_t crrctTime = time(0);
    char* crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char* fileNameMsgFormat2 = fileNameMsgFormat;

    short int avabialeFileName = 1;

    char filename[102400];
    char msg[102400];

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[36m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "TRACE", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "TRACE", msg);

        fclose(log);
    }
    
    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}

#else
void* dlogger_log_trace_thread(void* fileNameMsgFormat){

    const time_t crrctTime = time(0);
    char *crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char fileNameMsgFormat2[102400];

    snprintf(fileNameMsgFormat2, 102400, "%s", fileNameMsgFormat);

    short int avabialeFileName = 1;

    char filename[102400] = "";
    char msg[102400] = "";

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[36m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "TRACE", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "TRACE", msg);

        fclose(log);
    }

    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}
#endif
int dlogger_log_trace(dlogger* dlggr ,char *msg){
    char fileNameMsgFormat[102400];

    if (dlggr->logFileName[0] != '\0')
    {
        strcat(fileNameMsgFormat, dlggr->logFileName);
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
    else
    {
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
#ifdef WIN32
    DWORD threadId;
    HANDLE threadHandle = CreateThread(NULL, 0, dlogger_log_trace_thread,(LPVOID)(fileNameMsgFormat), 0, &threadId);
    if (threadHandle == NULL)
    {
        printf("[DLOGGER] DLOGGER ERROR: LOG TRACE BASARISIZ!\n");
 
        return -1;
    }

    CloseHandle(threadHandle);
#else

    pthread_t pt1;

    pthread_create(&pt1, NULL, dlogger_log_trace_thread, fileNameMsgFormat);

#endif
    
    return 0;
}

#ifdef WIN32

DWORD WINAPI dlogger_log_warn_thread(LPVOID fileNameMsgFormat)
{
    const time_t crrctTime = time(0);
    char* crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char* fileNameMsgFormat2 = fileNameMsgFormat;

    short int avabialeFileName = 1;

    char filename[102400];
    char msg[102400];

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[33m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "WARN", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "WARN", msg);

        fclose(log);
    }
    
    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}

#else
void* dlogger_log_warn_thread(void* fileNameMsgFormat){

    const time_t crrctTime = time(0);
    char *crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char fileNameMsgFormat2[102400];

    snprintf(fileNameMsgFormat2, 102400, "%s", fileNameMsgFormat);

    short int avabialeFileName = 1;

    char filename[102400] = "";
    char msg[102400] = "";

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[36m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "WARN", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "WARN", msg);

        fclose(log);
    }

    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}
#endif
int dlogger_log_warn(dlogger* dlggr ,char *msg){
    char fileNameMsgFormat[102400];

    if (dlggr->logFileName[0] != '\0')
    {
        strcat(fileNameMsgFormat, dlggr->logFileName);
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
    else
    {
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
#ifdef WIN32
    DWORD threadId;
    HANDLE threadHandle = CreateThread(NULL, 0, dlogger_log_warn_thread,(LPVOID)(fileNameMsgFormat), 0, &threadId);
    if (threadHandle == NULL)
    {
        printf("[DLOGGER] DLOGGER ERROR: LOG WARN BASARISIZ!\n");
 
        return -1;
    }

    CloseHandle(threadHandle);
#else

    pthread_t pt1;

    pthread_create(&pt1, NULL, dlogger_log_warn_thread, fileNameMsgFormat);

#endif
    
    return 0;
}

#ifdef WIN32

DWORD WINAPI dlogger_log_err_thread(LPVOID fileNameMsgFormat)
{
    const time_t crrctTime = time(0);
    char* crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char* fileNameMsgFormat2 = fileNameMsgFormat;

    short int avabialeFileName = 1;

    char filename[102400];
    char msg[102400];

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[31m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "ERROR", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "ERROR", msg);

        fclose(log);
    }
    
    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}

#else
void* dlogger_log_err_thread(void* fileNameMsgFormat){

    const time_t crrctTime = time(0);
    char *crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char fileNameMsgFormat2[102400];

    snprintf(fileNameMsgFormat2, 102400, "%s", fileNameMsgFormat);

    short int avabialeFileName = 1;

    char filename[102400] = "";
    char msg[102400] = "";

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[31m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "ERROR", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "ERROR", msg);

        fclose(log);
    }

    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}
#endif
int dlogger_log_err(dlogger* dlggr ,char *msg){
    char fileNameMsgFormat[102400];

    if (dlggr->logFileName[0] != '\0')
    {
        strcat(fileNameMsgFormat, dlggr->logFileName);
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
    else
    {
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
#ifdef WIN32
    DWORD threadId;
    HANDLE threadHandle = CreateThread(NULL, 0, dlogger_log_err_thread,(LPVOID)(fileNameMsgFormat), 0, &threadId);
    if (threadHandle == NULL)
    {
        printf("[DLOGGER] DLOGGER ERROR: LOG ERROR BASARISIZ!\n");
 
        return -1;
    }

    CloseHandle(threadHandle);
#else

    pthread_t pt1;

    pthread_create(&pt1, NULL, dlogger_log_err_thread, fileNameMsgFormat);

#endif
    
    return 0;
}

#ifdef WIN32

DWORD WINAPI dlogger_log_ftl_thread(LPVOID fileNameMsgFormat)
{
    const time_t crrctTime = time(0);
    char* crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char* fileNameMsgFormat2 = fileNameMsgFormat;

    short int avabialeFileName = 1;

    char filename[102400];
    char msg[102400];

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[35m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "FATAL", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "FATAL", msg);

        fclose(log);
    }
    
    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}

#else
void* dlogger_log_ftl_thread(void* fileNameMsgFormat){

    const time_t crrctTime = time(0);
    char *crrctTimeStr = ctime(&crrctTime);
    for (size_t i = 0; i < strlen(crrctTimeStr); i++)
        if (crrctTimeStr[i] == '\n')
            crrctTimeStr[i] = '\0';
    
    char fileNameMsgFormat2[102400];

    snprintf(fileNameMsgFormat2, 102400, "%s", fileNameMsgFormat);

    short int avabialeFileName = 1;

    char filename[102400] = "";
    char msg[102400] = "";

    for (size_t i = 0; i < strlen(fileNameMsgFormat2); i++)
    {
        if (fileNameMsgFormat2[i] == '|')
            avabialeFileName = 0;
        if (avabialeFileName)
            filename[strlen(filename)] = fileNameMsgFormat2[i];
        else
            if (fileNameMsgFormat2[i] != '|')
                msg[strlen(msg)] = fileNameMsgFormat2[i];
    }

    if (filename[0] == '\0')
    {
        printf("\x1b[35m" "%s [%s] %s\n" "\x1b[0m", crrctTimeStr, "FATAL", msg);
    }
    else
    {
        FILE *log = fopen(filename, "a");
        
        fprintf(log,"%s [%s] %s\n", crrctTimeStr, "ERROR", msg);

        fclose(log);
    }

    snprintf(fileNameMsgFormat2, strlen(fileNameMsgFormat2), "%c", '\0');
}
#endif
int dlogger_log_ftl(dlogger* dlggr ,char *msg){
    char fileNameMsgFormat[102400];

    if (dlggr->logFileName[0] != '\0')
    {
        strcat(fileNameMsgFormat, dlggr->logFileName);
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
    else
    {
        strcat(fileNameMsgFormat, "|");
        strcat(fileNameMsgFormat, msg);
    }
#ifdef WIN32
    DWORD threadId;
    HANDLE threadHandle = CreateThread(NULL, 0, dlogger_log_ftl_thread,(LPVOID)(fileNameMsgFormat), 0, &threadId);
    if (threadHandle == NULL)
    {
        printf("[DLOGGER] DLOGGER ERROR: LOG FATAL BASARISIZ!\n");
 
        return -1;
    }

    CloseHandle(threadHandle);
#else

    pthread_t pt1;

    pthread_create(&pt1, NULL, dlogger_log_ftl_thread, fileNameMsgFormat);

#endif
    
    return 0;
}