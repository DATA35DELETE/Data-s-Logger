#ifndef _DLOGGER_H
#define _DLOGGER_H

enum log_entry{ // Konsol mu yoksa dosya olduğunu belirlemek için Enumlu değişkenler
    logOfConsole = 0,
    logOfFile,
};

typedef struct dlogger_s // Logger için yapı
{
    int logEntry; // Log girişi için değişken
    char logFileName[1024]; // Loglanacak dosyanın ismi
} dlogger; // Kolay kullanım için typedef ile atama

extern void dlogger_init(dlogger* dlggr ,int logOf, char* logFileName); // dlogger başlatıcı fonksiyonu

extern int dlogger_log_info(dlogger* dlggr ,char* msg); // INFO seviyesi için fonksiyon
extern int dlogger_log_debug(dlogger* dlggr ,char *msg);  // DEBUG seviyesi için fonksiyon
extern int dlogger_log_trace(dlogger* dlggr ,char *msg);  // TRACE seviyesi için fonksiyon
extern int dlogger_log_warn(dlogger* dlggr ,char *msg);  // WARN seviyesi için fonksiyon
extern int dlogger_log_err(dlogger* dlggr ,char *msg);  // ERROR seviyesi için fonksiyon
extern int dlogger_log_ftl(dlogger* dlggr ,char *msg);  // FATAL seviyesi için fonksiyon

#endif