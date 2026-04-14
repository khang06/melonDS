#include <pthread.h>
#include <semaphore.h>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>
#include <dlfcn.h>
#include <errno.h>
#include <functional>
#include <string>

#include "Platform.h"

namespace melonDS::Platform {

Mutex* Mutex_Create() {
    pthread_mutex_t* m = new pthread_mutex_t;
    pthread_mutex_init(m, nullptr);
    return (Mutex*) m;
}

void Mutex_Free(Mutex* mutex) {
    pthread_mutex_t* m = (pthread_mutex_t*) mutex;
    pthread_mutex_destroy(m);
    delete m;
}

void Mutex_Lock(Mutex* mutex) {
    pthread_mutex_lock((pthread_mutex_t*) mutex);
}

void Mutex_Unlock(Mutex* mutex) {
    pthread_mutex_unlock((pthread_mutex_t*) mutex);
}

bool Mutex_TryLock(Mutex* mutex) {
    return pthread_mutex_trylock((pthread_mutex_t*) mutex) == 0;
}

Semaphore* Semaphore_Create() {
    sem_t* s = new sem_t;
    sem_init(s, 0, 0);
    return (Semaphore*) s;
}

void Semaphore_Free(Semaphore* sema) {
    sem_t* s = (sem_t*) sema;
    sem_destroy(s);
    delete s;
}

void Semaphore_Reset(Semaphore* sema) {
    sem_t* s = (sem_t*) sema;
    while (sem_trywait(s) == 0);
}

void Semaphore_Wait(Semaphore* sema) {
    sem_wait((sem_t*) sema);
}

bool Semaphore_TryWait(Semaphore* sema, int timeout_ms) {
    if (!timeout_ms)
        return sem_trywait((sem_t*) sema) == 0;

    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += timeout_ms / 1000;
    ts.tv_nsec += (timeout_ms % 1000) * 1000000;
    if (ts.tv_nsec >= 1000000000) {
        ts.tv_sec += 1;
        ts.tv_nsec -= 1000000000;
    }

    return sem_timedwait((sem_t*) sema, &ts) == 0;
}

void Semaphore_Post(Semaphore* sema, int count) {
    for (int i = 0; i < count; i++)
        sem_post((sem_t*) sema);
}

struct Thread {
    pthread_t thread;
    std::function<void()> func;
};

static void* ThreadEntry(void* data) {
    Thread* t = (Thread*)data;
    t->func();
    return nullptr;
}

Thread* Thread_Create(std::function<void()> func) {
    Thread* t = new Thread;
    t->func = func;
    if (pthread_create(&t->thread, nullptr, ThreadEntry, t) != 0) {
        delete t;
        return nullptr;
    }
    return t;
}

void Thread_Free(Thread* thread) {
    delete thread;
}

void Thread_Wait(Thread* thread) {
    pthread_join(thread->thread, nullptr);
}

void Sleep(u64 usecs) {
    usleep(usecs);
}

u64 GetMSCount() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (u64)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

u64 GetUSCount() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (u64)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

std::string GetLocalFilePath(const std::string& filename) {
    return filename;
}

FileHandle* OpenFile(const std::string& path, FileMode mode) {
    if ((mode & (FileMode::Read | FileMode::Write | FileMode::Append)) == FileMode::None)
        return nullptr;

    bool exists = (access(path.c_str(), F_OK) == 0);

    char accessMode;
    if (mode & FileMode::Append) accessMode = 'a';
    else if (!(mode & FileMode::Write)) accessMode = 'r';
    else if (mode & FileMode::NoCreate) accessMode = 'r';
    else if ((mode & FileMode::Preserve) && exists) accessMode = 'r';
    else accessMode = 'w';

    std::string modeStr;
    modeStr += accessMode;
    if ((mode & FileMode::Read) && (mode & FileMode::Write)) modeStr += '+';
    else if ((mode & FileMode::Write) && accessMode == 'r') modeStr += '+';

    if (!(mode & FileMode::Text)) modeStr += 'b';

    FILE* f = fopen(path.c_str(), modeStr.c_str());
    return (FileHandle*)f;
}

FileHandle* OpenLocalFile(const std::string& path, FileMode mode) {
    return OpenFile(path, mode);
}

bool FileExists(const std::string& name) {
    struct stat s;
    return stat(name.c_str(), &s) == 0;
}

bool LocalFileExists(const std::string& name) {
    return FileExists(name);
}

bool CheckFileWritable(const std::string& filepath) {
    if (access(filepath.c_str(), W_OK) == 0) return true;
    if (errno == ENOENT) {
        FILE* f = fopen(filepath.c_str(), "ab");
        if (f) {
            fclose(f);
            remove(filepath.c_str());
            return true;
        }
    }
    return false;
}

bool CheckLocalFileWritable(const std::string& filepath) {
    return CheckFileWritable(filepath);
}

bool CloseFile(FileHandle* file) {
    return fclose((FILE*)file) == 0;
}

bool IsEndOfFile(FileHandle* file) {
    return feof((FILE*)file) != 0;
}

bool FileReadLine(char* str, int count, FileHandle* file) {
    return fgets(str, count, (FILE*)file) != nullptr;
}

u64 FilePosition(FileHandle* file) {
    return ftell((FILE*)file);
}

bool FileSeek(FileHandle* file, s64 offset, FileSeekOrigin origin) {
    int stdorigin;
    switch (origin) {
        case FileSeekOrigin::Start: stdorigin = SEEK_SET; break;
        case FileSeekOrigin::Current: stdorigin = SEEK_CUR; break;
        case FileSeekOrigin::End: stdorigin = SEEK_END; break;
    }
    return fseek((FILE*)file, offset, stdorigin) == 0;
}

void FileRewind(FileHandle* file) {
    rewind((FILE*)file);
}

u64 FileRead(void* data, u64 size, u64 count, FileHandle* file) {
    return fread(data, size, count, (FILE*)file);
}

bool FileFlush(FileHandle* file) {
    return fflush((FILE*)file) == 0;
}

u64 FileWrite(const void* data, u64 size, u64 count, FileHandle* file) {
    return fwrite(data, size, count, (FILE*)file);
}

u64 FileWriteFormatted(FileHandle* file, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    u64 ret = vfprintf((FILE*)file, fmt, args);
    va_end(args);
    return ret;
}

u64 FileLength(FileHandle* file) {
    FILE* f = (FILE*)file;
    long pos = ftell(f);
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, pos, SEEK_SET);
    return len;
}

void Log(LogLevel level, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);

    const char* levelStr = "";
    switch (level) {
        case LogLevel::Debug: levelStr = "DEBUG"; break;
        case LogLevel::Info: levelStr = "INFO"; break;
        case LogLevel::Warn: levelStr = "WARN"; break;
        case LogLevel::Error: levelStr = "ERROR"; break;
    }

    fprintf(stderr, "[%s] ", levelStr);
    vfprintf(stderr, fmt, args);

    va_end(args);
}

void Mic_Start(void* userdata) {}
void Mic_Stop(void* userdata) {}
int Mic_ReadInput(s16* data, int maxlength, void* userdata) {
    memset(data, 0, maxlength * sizeof(s16));
    return maxlength;
}

void SignalStop(StopReason reason, void* userdata) {}

void Camera_Start(int num, void* userdata) {}
void Camera_Stop(int num, void* userdata) {}
void Camera_CaptureFrame(int num, u32* frame, int width, int height, bool yuv, void* userdata) {
    if (yuv)
        memset(frame, 0, width * height * sizeof(u16));
    else
        memset(frame, 0, width * height * sizeof(u32));
}

void MP_Begin(void* userdata) {}
void MP_End(void* userdata) {}
int MP_SendPacket(u8* data, int len, u64 timestamp, void* userdata) { return 0; }
int MP_RecvPacket(u8* data, u64* timestamp, void* userdata) { return 0; }
int MP_SendCmd(u8* data, int len, u64 timestamp, void* userdata) { return 0; }
int MP_SendReply(u8* data, int len, u64 timestamp, u16 aid, void* userdata) { return 0; }
int MP_SendAck(u8* data, int len, u64 timestamp, void* userdata) { return 0; }
int MP_RecvHostPacket(u8* data, u64* timestamp, void* userdata) { return 0; }
u16 MP_RecvReplies(u8* data, u64 timestamp, u16 aidmask, void* userdata) { return 0; }

int Net_SendPacket(u8* data, int len, void* userdata) { return 0; }
int Net_RecvPacket(u8* data, void* userdata) { return 0; }

AACDecoder* AAC_Init() { return nullptr; }
void AAC_DeInit(AACDecoder* dec) {}
bool AAC_Configure(AACDecoder* dec, int frequency, int channels) { return false; }
bool AAC_DecodeFrame(AACDecoder* dec, const void* input, int inputlen, void* output, int outputlen) { return false; }

void WriteNDSSave(const u8* savedata, u32 savelen, u32 writeoffset, u32 writelen, void* userdata) {}
void WriteGBASave(const u8* savedata, u32 savelen, u32 writeoffset, u32 writelen, void* userdata) {}

void WriteFirmware(const Firmware& firmware, u32 writeoffset, u32 writelen, void* userdata) {}
void WriteDateTime(int year, int month, int day, int hour, int minute, int second, void* userdata) {}

bool Addon_KeyDown(KeyType type, void* userdata) { return false; }
void Addon_RumbleStart(u32 len, void* userdata) {}
void Addon_RumbleStop(void* userdata) {}
float Addon_MotionQuery(MotionQueryType type, void* userdata) { return 0; }

DynamicLibrary* DynamicLibrary_Load(const char* lib) {
    return (DynamicLibrary*)dlopen(lib, RTLD_LAZY);
}

void DynamicLibrary_Unload(DynamicLibrary* lib) {
    dlclose(lib);
}

void* DynamicLibrary_LoadFunction(DynamicLibrary* lib, const char* name) {
    return dlsym(lib, name);
}

}
