#if !defined(STR_ENC)
#define STR_ENC

class StrEnc {
private:
    char *s;
    int n;
public:
    StrEnc(const char *str, int len);
    ~StrEnc();
    const char *c_str();
};

StrEnc::StrEnc(const char *str, int len) : n(len) {
    s = new char[len + 1];
    for (int i = 0; i < len; i++) {
        s[i] = str[i] ^ 1; // Key luôn là 1
    }
    s[len] = 0;
}

StrEnc::~StrEnc() {
    s[0] = 0;
}

const char *StrEnc::c_str() {
    return s;
}

#endif
