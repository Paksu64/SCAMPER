#ifndef GAIT_COORDINATES_H
#define GAIT_COORDINATES_H

struct GaitStep {
  double x;
  double y;
  double z;
};

struct GaitCycle {
  GaitStep steps[4];
};

// Crawl Gait: Each leg moves individually
GaitCycle crawlGait[4] = {
  { { {-6, -8, -7}, {-6, -5, -7}, {-6, -5, -10}, {-6, -8, -10} } }, // FL
  { { { 6,  8, -7}, { 6, 11, -7}, { 6, 11, -10}, { 6,  8, -10} } }, // RR
  { { { 6, -8, -7}, { 6, -5, -7}, { 6, -5, -10}, { 6, -8, -10} } }, // FR
  { { {-6,  8, -7}, {-6, 11, -7}, {-6, 11, -10}, {-6,  8, -10} } }  // RL
};

// Tripod Gait: Moves 3 legs at once in phases
GaitCycle tripodGait[2] = {
  { { {-6, -8, -7}, { 6, 8, -7}, {-6, 8, -7}, {-6, -5, -10} } }, // Phase 1
  { { { 6, -8, -7}, {-6, 8, -7}, {-6, -5, -7}, { 6, -5, -10} } }  // Phase 2
};

// Wave Gait: One leg moves at a time in sequence
GaitCycle waveGait[4] = {
  { { {-6, -8, -7}, {-6, -5, -7}, {-6, -5, -10}, {-6, -8, -10} } }, // FL
  { { { 6, -8, -7}, { 6, -5, -7}, { 6, -5, -10}, { 6, -8, -10} } }, // FR
  { { {-6,  8, -7}, {-6, 11, -7}, {-6, 11, -10}, {-6,  8, -10} } }, // RL
  { { { 6,  8, -7}, { 6, 11, -7}, { 6, 11, -10}, { 6,  8, -10} } }  // RR
};

// Bound Gait: Front then rear legs together
GaitCycle boundGait[2] = {
  { { {-6, -8, -7}, { 6, -8, -7}, {-6, -5, -10}, { 6, -5, -10} } }, // Front
  { { {-6,  8, -7}, { 6,  8, -7}, {-6, 11, -10}, { 6, 11, -10} } }  // Rear
};

#endif