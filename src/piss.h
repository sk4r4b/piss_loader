/*
** p4p1: http://p4p1.github.io/
** Created on: Wed 25 Nov 2026 02:11:06 PM CET
** piss.h
** File description:
**  The header for for the piss loader. This has the sk4r4b dependencies everywhere
**  so it won't compile for you sorry.
*/

#ifndef PISS_H_
#define PISS_H_

#define RESOLVER_OPTIMIZATION
#include "sk4r4b.h"
#include <windows.h>
#include <winternl.h>

# define NTOHS(n)	(unsigned short)((((unsigned short)(n) & 0xff) << 8) | (((unsigned short)(n) >> 8) & 0xff))

#define piss_b64_encode sk4r4b_b64_encode
#define piss_free sk4r4b_free
#define piss_malloc sk4r4b_malloc
#define piss_memcpy sk4r4b_memcpy
#define piss_strncpy sk4r4b_strncpy
#define piss_strncmp sk4r4b_strncmp
#define piss_lower_case_inplace sk4r4b_lower_case_inplace
#define piss_strndup sk4r4b_strndrup
#define piss_strlen sk4r4b_strlen
#define piss_snprintf sk4r4b_snprintf

/*
 * NTDLL crap that should be defined
 */
struct _PE_HDRS
{
	PBYTE                    pFileBuffer;
	DWORD                    dwFileSize;
	PIMAGE_NT_HEADERS        pImgNtHdrs;
	PIMAGE_SECTION_HEADER    pImgSecHdr;
	PIMAGE_DATA_DIRECTORY    pEntryImportDataDir;
	PIMAGE_DATA_DIRECTORY    pEntryBaseRelocDataDir;
	PIMAGE_DATA_DIRECTORY    pEntryTLSDataDir;
	PIMAGE_DATA_DIRECTORY    pEntryExceptionDataDir;
	PIMAGE_DATA_DIRECTORY    pEntryExportDataDir;
	BOOL                     bIsDLLFile;
};

#endif
