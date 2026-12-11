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