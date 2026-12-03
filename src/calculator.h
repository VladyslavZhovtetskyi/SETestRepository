#pragma once
#include <string>
double calculateY(double x, int n);
double parseNumber(const std::string& line);
int parseInteger(const std::string& line);
void validateXEnd(double xStart, double xEnd);
void validateStep(double step);
void validateN(int n);