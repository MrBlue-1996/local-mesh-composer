#include "LicenseManager.h"
#include <openssl/sha.h>

LicenseManager::LicenseManager()
{
    // Check for stored license on init
    auto appProps = juce::PropertiesFile::Options();
    appProps.applicationName = "LocalMeshComposer";
    appProps.filenameSuffix = ".settings";
    appProps.osxLibrarySubFolder = "Application Support";
    
    juce::PropertiesFile props(appProps);
    savedKey = props.getValue("licenseKey", "");
    
    if (!savedKey.isEmpty())
        fullVersion = validateKey(savedKey);
}

void LicenseManager::activateLicense(const juce::String& key)
{
    if (validateKey(key))
    {
        fullVersion = true;
        savedKey = key;
        
        // Persist license
        auto appProps = juce::PropertiesFile::Options();
        appProps.applicationName = "LocalMeshComposer";
        appProps.filenameSuffix = ".settings";
        appProps.osxLibrarySubFolder = "Application Support";
        
        juce::PropertiesFile props(appProps);
        props.setValue("licenseKey", key);
        props.saveIfNeeded();
    }
}

bool LicenseManager::validateKey(const juce::String& key)
{
    // Simple validation: check if key matches expected format
    // In production, this would verify against Stripe webhook-generated keys
    
    if (key.length() != 32)
        return false;
    
    // Check for test key pattern: LMCP-xxxx-xxxx-xxxx-xxxx
    if (key.startsWith("LMCP-"))
    {
        auto parts = juce::StringArray::fromTokens(key, "-", "");
        if (parts.size() == 5)
        {
            // Verify checksum (last segment)
            juce::String toHash = parts[0] + parts[1] + parts[2] + parts[3];
            juce::String hash = hashKey(toHash).substring(0, 4);
            return hash.equalsIgnoreCase(parts[4]);
        }
    }
    
    return false;
}

juce::String LicenseManager::hashKey(const juce::String& key)
{
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, key.toRawUTF8(), key.length());
    SHA256_Final(hash, &sha256);
    
    juce::String result;
    for (int i = 0; i < 4; ++i)
        result += juce::String::toHexString(hash[i]).paddedLeft('0', 2);
    
    return result.toUpperCase();
}

juce::String LicenseManager::getStatus() const
{
    if (fullVersion)
        return "Full version activated";
    else
        return "Free version (4-bar limit)";
}
