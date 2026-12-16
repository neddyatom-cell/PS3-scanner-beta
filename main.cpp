#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>
#include <io/pad.h>
#include <sysutil/sysutil.h>

static volatile int g_running = 1;
static unsigned long g_scanned = 0;
static unsigned long g_attention = 0;
static unsigned long g_unknown = 0;

static void exit_callback(uint64_t status, uint64_t param, void *arg)
{
    (void)param; (void)arg;
    if (status == SYSUTIL_EXIT_GAME) g_running = 0;
}

static const char *classify_file(const char *path, unsigned long long size,
                                 const unsigned char *head, size_t n,
                                 const char **reason)
{
    const char *ext = strrchr(path, '.');
    if (ext) {
        if (strcmp(ext, ".pkg") == 0 || strcmp(ext, ".PKG") == 0) {
            if (n >= 4 && head[0] == 0x7f && head[1] == 'P' && head[2] == 'K' && head[3] == 'G') {
                *reason = "Cabecalho PKG reconhecido; integridade completa ainda nao validada.";
                return "ATENCAO";
            }
            *reason = "Extensao PKG sem cabecalho PKG reconhecido; pode estar corrompido ou disfarçado.";
            return "SUPERVISAO";
        }
        if (strcmp(ext, ".pup") == 0 || strcmp(ext, ".PUP") == 0) {
            if (n >= 4 && head[0] == 'S' && head[1] == 'C' && head[2] == 'E' && head[3] == 'U') {
                *reason = "Cabecalho PUP reconhecido; estrutura interna nao validada nesta versao.";
                return "ATENCAO";
            }
            *reason = "Extensao PUP sem cabecalho esperado; verificar origem e integridade.";
            return "SUPERVISAO";
        }
    }
    if (n >= 4 && head[0] == 0x7f && head[1] == 'E' && head[2] == 'L' && head[3] == 'F') {
        *reason = "Cabecalho ELF reconhecido; analise de segmentos ainda nao implementada.";
        return "ATENCAO";
    }
    if (n >= 4 && head[0] == 'S' && head[1] == 'C' && head[2] == 'E' && head[3] == 0) {
        *reason = "Cabecalho SCE/SELF reconhecido; conteudo nao foi decifrado nem executado.";
        return "ATENCAO";
    }
    (void)size;
    *reason = "Nenhum indicador basico encontrado; arquivo nao foi considerado comprovadamente seguro.";
    return "INCONCLUSIVO";
}

static void inspect_file(const char *path)
{
    struct stat st;
    if (lstat(path, &st) != 0 || !S_ISREG(st.st_mode)) return;

    FILE *f = fopen(path, "rb");
    if (!f) return;
    unsigned char head[64];
    size_t n = fread(head, 1, sizeof(head), f);
    fclose(f);

    const char *reason = "";
    const char *status = classify_file(path, (unsigned long long)st.st_size, head, n, &reason);
    ++g_scanned;
    if (strcmp(status, "ATENCAO") == 0 || strcmp(status, "SUPERVISAO") == 0) ++g_attention;
    if (strcmp(status, "INCONCLUSIVO") == 0) ++g_unknown;

    printf("\n[%s] %s\n", status, path);
    printf("  Tamanho: %llu bytes\n", (unsigned long long)st.st_size);
    printf("  Parecer: %s\n", reason);
}

static void scan_dir(const char *root, unsigned int depth)
{
    if (depth > 12 || !g_running) return;
    DIR *d = opendir(root);
    if (!d) return;
    struct dirent *e;
    while ((e = readdir(d)) != NULL && g_running) {
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        char path[PATH_MAX];
        int written = snprintf(path, sizeof(path), "%s/%s", root, e->d_name);
        if (written < 0 || (size_t)written >= sizeof(path)) continue;
        struct stat st;
        if (lstat(path, &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) scan_dir(path, depth + 1);
        else if (S_ISREG(st.st_mode)) inspect_file(path);
    }
    closedir(d);
}

int main(int argc, char **argv)
{
    (void)argc; (void)argv;
    sysUtilRegisterCallback(0, exit_callback, NULL);
    ioPadInit(7);

    printf("\n========================================\n");
    printf("       PS3 SECURITY SCANNER - BASE      \n");
    printf("       PORT NATIVO / PSL1GHT            \n");
    printf("========================================\n");
    printf("Modo: SOMENTE LEITURA. Nada sera alterado.\n");
    printf("Alvo inicial: /dev_usb000\n");
    printf("Aguarde a analise...\n");

    struct stat st;
    if (stat("/dev_usb000", &st) == 0 && S_ISDIR(st.st_mode)) {
        scan_dir("/dev_usb000", 0);
    } else {
        printf("\nUSB /dev_usb000 nao encontrado. Conecte uma unidade e reinicie o scanner.\n");
    }

    printf("\n============== RESUMO ==============\n");
    printf("Arquivos analisados: %lu\n", g_scanned);
    printf("Precisam de supervisao: %lu\n", g_attention);
    printf("Inconclusivos: %lu\n", g_unknown);
    printf("Nenhum arquivo foi modificado.\n");
    printf("\nPressione X para sair.\n");

    while (g_running) {
        sysUtilCheckCallback();
        padInfo pad_info;
        if (ioPadGetInfo(&pad_info) == 0 && pad_info.status[0]) {
            padData pad_data;
            if (ioPadGetData(0, &pad_data) == 0 && (pad_data.BTN_CROSS)) break;
        }
    }
    ioPadEnd();
    return 0;
}
