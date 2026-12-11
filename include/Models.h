// Models.h - Core domain classes for RoutePulse
// User, Vehicle, Location, Request/Trip and small helper utilities.
#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <cstdlib>
#include <cstdio>
using std::string;

enum Role { PASSENGER = 0, DRIVER = 1, ADMIN = 2 };
enum ReqType { RIDE = 0, PARCEL = 1 };
enum Status { PENDING = 0, ASSIGNED = 1, PICKED_UP = 2, IN_TRANSIT = 3,
              COMPLETED = 4, CANCELLED = 5 };
enum Zone { CAMPUS = 0, INTERCITY = 1 };

inline const char* roleName(int r) {
    return r == PASSENGER ? "Passenger/Sender" : (r == DRIVER ? "Driver/Rider" : "Admin");
}
inline const char* statusName(int s) {
    switch (s) {
        case PENDING:    return "Pending";
        case ASSIGNED:   return "Assigned";
        case PICKED_UP:  return "Picked Up";
        case IN_TRANSIT: return "In Transit";
        case COMPLETED:  return "Completed";
        default:         return "Cancelled";
    }
}
inline const char* zoneName(int z) { return z == CAMPUS ? "Campus" : "Intercity"; }

// ---- helpers --------------------------------------------------------------
// Splits a pipe-delimited line into at most maxParts fields. Returns count.
inline int splitPipe(const string& line, string parts[], int maxParts) {
    int n = 0;
    string cur;
    for (size_t i = 0; i <= line.size(); i++) {
        if (i == line.size() || line[i] == '|') {
            if (n < maxParts) parts[n++] = cur;
            cur.clear();
        } else cur += line[i];
    }
    return n;
}
inline int toInt(const string& s)    { return std::atoi(s.c_str()); }
inline double toDbl(const string& s) { return std::atof(s.c_str()); }
inline string num(double v, int prec = 2) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%.*f", prec, v);
    return string(buf);
}
// Simple (educational, NOT cryptographic) password hash: FNV-1a 64-bit.
inline string hashPassword(const string& pw) {
    unsigned long long h = 1469598103934665603ULL;
    for (size_t i = 0; i < pw.size(); i++) {
        h ^= (unsigned char)pw[i];
        h *= 1099511628211ULL;

    char buf[32];
    std::snprintf(buf, sizeof(buf), "%016llx", h);