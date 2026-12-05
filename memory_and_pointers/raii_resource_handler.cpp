#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

class ResourceHandler {
private:
    std::fstream* p_pFileStream;
    std::string p_sFilePath;
    bool p_bIsResourceOpen;

    void vReleaseResource() {
        if (p_bIsResourceOpen && p_pFileStream != nullptr) {
            p_pFileStream->close();
            std::cout << "Resource released: " << p_sFilePath << std::endl;
        }
        delete p_pFileStream;
        p_pFileStream = nullptr;
        p_bIsResourceOpen = false;
    }

    void vOpenResource(const std::string& sPath) {
        p_sFilePath = sPath;
        p_pFileStream = new std::fstream();
        p_pFileStream->open(p_sFilePath, std::ios::in | std::ios::out | std::ios::app);
        if (p_pFileStream->is_open()) {
            p_bIsResourceOpen = true;
            std::cout << "Resource acquired: " << p_sFilePath << std::endl;
        } else {
            std::cout << "Failed to acquire resource: " << p_sFilePath << std::endl;
            delete p_pFileStream;
            p_pFileStream = nullptr;
            p_bIsResourceOpen = false;
        }
    }

public:
    ResourceHandler()
        : p_pFileStream(nullptr), p_sFilePath(""), p_bIsResourceOpen(false) {
        std::cout << "ResourceHandler created (no resource bound)" << std::endl;
    }

    explicit ResourceHandler(const std::string& sPath)
        : p_pFileStream(nullptr), p_sFilePath(""), p_bIsResourceOpen(false) {
        vOpenResource(sPath);
    }

    // reopen own handle so copies don't share one fstream
    ResourceHandler(const ResourceHandler& other)
        : p_pFileStream(nullptr), p_sFilePath(other.p_sFilePath), p_bIsResourceOpen(false) {
        if (other.p_bIsResourceOpen) {
            vOpenResource(other.p_sFilePath);
        } else {
            std::cout << "Copied ResourceHandler (no active resource)" << std::endl;
        }
    }

    ResourceHandler& operator=(const ResourceHandler& other) {
        // self-assignment check before closing current handle
        if (this != &other) {
            vReleaseResource();
            p_sFilePath = other.p_sFilePath;
            if (other.p_bIsResourceOpen) {
                vOpenResource(other.p_sFilePath);
            }
        }
        return *this;
    }

    ~ResourceHandler() {
        vReleaseResource();
        std::cout << "ResourceHandler destroyed" << std::endl;
    }

    bool bIsOpen() const { return p_bIsResourceOpen; }

    void vWriteData(const std::string& sData) {
        if (p_bIsResourceOpen && p_pFileStream != nullptr) {
            *p_pFileStream << sData << std::endl;
            std::cout << "Data written to " << p_sFilePath << std::endl;
        } else {
            std::cout << "Cannot write - resource not available." << std::endl;
        }
    }
};

int main() {
    std::cout << "=== Testing RAII ResourceHandler ===" << std::endl;
    const std::string sTempFile = "raii_demo_temp.txt";

    ResourceHandler handler1;
    std::cout << "Handler1 open: " << (handler1.bIsOpen() ? "true" : "false") << std::endl;

    {
        ResourceHandler handler2(sTempFile);
        std::cout << "Handler2 open: " << (handler2.bIsOpen() ? "true" : "false") << std::endl;
        if (handler2.bIsOpen()) {
            handler2.vWriteData("Testing RAII resource management");
        }

        ResourceHandler handler3 = handler2;
        std::cout << "Handler3 open: " << (handler3.bIsOpen() ? "true" : "false") << std::endl;
        handler3.vWriteData("Second line from copied handler");

        std::cout << "\n--- Leaving scope (automatic cleanup) ---" << std::endl;
    }

    ResourceHandler handler4("nonexistent_dir/invalid_file.txt");
    std::cout << "Handler4 open: " << (handler4.bIsOpen() ? "true" : "false") << std::endl;
    handler4.vWriteData("This write should fail cleanly");

    std::remove(sTempFile.c_str()); // remove demo temp file
    std::cout << "\n=== Program Ending ===" << std::endl;
    return 0;
}
