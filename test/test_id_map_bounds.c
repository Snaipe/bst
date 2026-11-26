#include <assert.h>
#include <sys/mman.h>
#include <unistd.h>

#include "../userns.h"

/* Put the array against a protected page. If we read one element
   past the end, the test will fail even without ASan. */
static struct id_range *guarded_map(size_t pagesize)
{
	void *mapping = mmap(NULL, pagesize * 2, PROT_READ | PROT_WRITE,
			MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	assert(mapping != MAP_FAILED);
	assert(mprotect((char *) mapping + pagesize, pagesize, PROT_NONE) == 0);
	return (struct id_range *) ((char *) mapping + pagesize - sizeof (id_map));
}

int main(void)
{
	long pagesize = sysconf(_SC_PAGESIZE);
	assert(pagesize >= (long) sizeof (id_map));
	struct id_range *allotted = guarded_map((size_t) pagesize);
	struct id_range *map = guarded_map((size_t) pagesize);
	struct id_range *onto = guarded_map((size_t) pagesize);
	id_map out = {0};
	struct id id = { .id = 1000, .name = "test" };

	id_map_generate(allotted, out, "/dev/null", &id);
	assert(out[0].inner == 0 && out[0].outer == 1000 && out[0].length == 1);
	assert(out[1].length == 0);

	onto[0] = (struct id_range) { .inner = 1000, .outer = 2000, .length = 1 };
	id_map_project(map, onto, out);
	assert(out[0].length == 0);

	map[0] = (struct id_range) { .inner = 0, .outer = 1000, .length = 1 };
	onto[0] = (struct id_range) {0};
	id_map_project(map, onto, out);
	assert(out[0].length == 0);

	onto[0] = (struct id_range) { .inner = 1000, .outer = 2000, .length = 1 };
	id_map_project(map, onto, out);
	assert(out[0].inner == 0 && out[0].outer == 1000 && out[0].length == 1);
	assert(out[1].length == 0);
	return 0;
}
