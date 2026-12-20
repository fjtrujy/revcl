#ifndef WRANGLE_FUNC_H
#define WRANGLE_FUNC_H

class ScheduleTable;
struct wrangleCand;

// The candidate selectors all receive this concrete record. Preserve the
// historical mangled parameter type only in the original binary build.
#ifdef REVCL_VCL_NATIVE_ABI
typedef bool (*wrangleFunc)(ScheduleTable *, wrangleCand *);
#else
typedef bool (*wrangleFunc)(ScheduleTable *, int *);
#endif

#endif
