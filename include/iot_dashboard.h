#ifndef IOT_DASHBOARD_H
#define IOT_DASHBOARD_H

// Web dashboard module.
// Brings up Wi-Fi, camera streaming, and HTTP API endpoints.

// Configure Wi-Fi and start camera + web servers.
// ssid/password may be constant strings or come from elsewhere.
void iotDashboardBegin(const char *ssid, const char *password);

// Periodic dashboard maintenance hook.
// Current implementation is task-driven and lightweight.
void iotDashboardLoop(void); 

#endif // IOT_DASHBOARD_H