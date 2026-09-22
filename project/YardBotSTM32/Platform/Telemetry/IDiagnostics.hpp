#pragma once

namespace Platform::Telemetry
{

class IDiagnostics
{
public:
    virtual ~IDiagnostics() = default;

    virtual void logInfo(const char* message) = 0;
    virtual void logWarning(const char* message) = 0;
    virtual void logError(const char* message) = 0;
};

}