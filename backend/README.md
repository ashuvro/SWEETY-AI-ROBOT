# SWEETY Backend

The backend will securely connect SWEETY/Android clients to the Gemini API and speech services.

## Planned responsibilities
- Authenticate and validate device requests
- Call Gemini using a server-side API key
- Provide Bangla speech-to-text and text-to-speech integration
- Return compact responses suitable for the ESP32-C3
- Enforce request limits and safe error handling

## Secret management
Store API keys in server environment variables or a managed secret store. Never commit keys, place them in public source code, or expose them to the ESP32 firmware or Android client.

## Status
Architecture notes only. No deployed service or API credentials are included in this repository.
