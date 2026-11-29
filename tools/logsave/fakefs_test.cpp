/* Host test for LOGbot SAVE (lv_ui.cpp r_log_save) against a fake SD that models the ESP32 Arduino 3.3.x + FatFs path:
 *  - File::size() on a file open for write = stat(path).st_size (vfs_api.cpp VFSFileImpl::size -> _getStat)
 *  - stat() = FatFs f_stat = the directory entry, whose size FatFs only writes on f_sync / f_close
 *    (ESP-IDF vfs_fat.c vfs_fat_stat -> f_stat; ff.c f_sync writes DIR_FileSize). newlib stdio buffering is a no-op here.
 * Build: tools/logsave/run.sh. R_LOG_SAVE_SRC is r_log_save() cut verbatim out of the lv_ui.cpp under test. */
#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <map>
#include <set>
#define FILE_READ "r"
#define FILE_WRITE "w"
#define LV_VERSION "v1.2.32"
static uint32_t g_ms = 754000;
static uint32_t millis() { return g_ms; }
struct FakeSerial { int printf(const char *f, ...) { va_list a; va_start(a, f); int r = vfprintf(stdout, f, a); va_end(a); return r; } } Serial;
struct Disk { std::map<std::string, std::string> data; std::map<std::string, size_t> dirent; std::set<std::string> dirs; bool present = true, full = false; } D;
struct File {
    std::string p; bool w = false, open = false;
    File() {}
    File(const std::string &path, bool wr) : p(path), w(wr), open(true) {}
    explicit operator bool() const { return open; }
    size_t printf(const char *f, ...) { char b[512]; va_list a; va_start(a, f); int n = vsnprintf(b, sizeof b, f, a); va_end(a);
        if (!open || !w || n <= 0 || D.full) return 0; D.data[p].append(b, n); return (size_t)n; }
    size_t size() const { return open ? D.dirent[p] : 0; }          /* stat(): dir entry, not the open handle */
    void flush() { if (open && w) D.dirent[p] = D.data[p].size(); }  /* fflush + fsync -> f_sync */
    void close() { flush(); open = false; }
};
struct FakeSD {
    bool exists(const char *p) { return D.data.count(p) || D.dirs.count(p); }
    bool mkdir(const char *p) { D.dirs.insert(p); return true; }
    File open(const char *p, const char *m) {
        std::string s(p), dir = s.substr(0, s.rfind('/'));
        if (!dir.empty() && !D.dirs.count(dir)) return File();       /* parent folder must exist */
        if (!strcmp(m, "w")) { D.data[s].clear(); D.dirent[s] = 0; return File(s, true); }
        return D.data.count(s) ? File(s, false) : File();
    }
} SD;
static bool cyd_sd_open() { return D.present; }
static void cyd_sd_close() {}
enum { LV_LOG_WIFI, LV_LOG_BLE, LV_LOG_SYS };
struct LvLogE { uint32_t ms; uint8_t kind; char t[64]; };
static LvLogE g_ring[8] = { {1000, 2, "BOOT v1.2.32 heap 141K"}, {2000, 2, "TOUCH cal saved"}, {9000, 0, "SCAN 14 APs"},
    {9100, 0, "AP HomeNet -48"}, {9200, 1, "BLE 6 devs"}, {60000, 2, "SD mounted 29.7G free"}, {61000, 0, "AP Guest -71"}, {62000, 1, "BLE tag -60"} };
static const LvLogE *lv_log_at(uint32_t q) { return q < 8 ? &g_ring[q] : nullptr; }
#include R_LOG_SAVE_SRC
static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { ++fails; printf("  FAIL: "); printf(__VA_ARGS__); printf("\n"); } else { printf("  ok: "); printf(__VA_ARGS__); printf("\n"); } } while (0)
int main()
{
    char path[40];
    printf("[1] fresh card, no /logs, filter ALL, 8 lines\n");
    int r = r_log_save(0, 0, 8, path, sizeof path);
    CHECK(r == 8, "returns 8 lines (got %d) -> chip shows SAVED", r);
    CHECK(!strcmp(path, "/logs/logbot_1.txt"), "path %s", path);
    CHECK(D.dirs.count("/logs"), "/logs created");
    CHECK(D.dirent[path] == D.data[path].size() && D.data[path].size() > 0, "file on card %zu B", D.data[path].size());
    printf("[2] second save, filter WIFI -> next free name, 3 lines\n");
    r = r_log_save(1, 0, 8, path, sizeof path);
    CHECK(r == 3 && !strcmp(path, "/logs/logbot_2.txt"), "returns %d, path %s", r, path);
    printf("[3] nothing under the filter (from==to) -> header only, 0 lines -> EMPTY\n");
    r = r_log_save(0, 8, 8, path, sizeof path);
    CHECK(r == 0, "returns %d", r);
    printf("[4] no card -> -1 (SD ERR)\n");
    D.present = false; r = r_log_save(0, 0, 8, path, sizeof path); D.present = true;
    CHECK(r == -1, "returns %d", r);
    printf("[5] card full (writes return 0) -> -1 (SD ERR)\n");
    D.full = true; r = r_log_save(0, 0, 8, path, sizeof path); D.full = false;
    CHECK(r == -1, "returns %d", r);
    printf("--- logbot_1.txt ---\n%s", D.data["/logs/logbot_1.txt"].c_str());
    printf("RESULT %s (%d fail)\n", fails ? "FAIL" : "PASS", fails);
    return fails ? 1 : 0;
}
