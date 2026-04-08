#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define DEVICE_PATH "/dev/of-overlay-ctl"

void usage(const char *progname)
{
	fprintf(stderr, "Usage: %s <command> [args]\n", progname);
	fprintf(stderr, "Commands:\n");
	fprintf(stderr, "  apply <overlay.dtbo>    Apply a device tree overlay\n");
	fprintf(stderr, "  list                    List applied overlays (not yet implemented)\n");
	fprintf(stderr, "  remove <id>             Remove an overlay (not yet implemented)\n");
}

int handle_apply(int argc, char *argv[])
{
	int fd_dev, fd_dtbo;
	struct stat st;
	char *buf;
	ssize_t n;

	if (argc != 1) {
		fprintf(stderr, "Usage: dto apply <overlay.dtbo>\n");
		return 1;
	}

	if (stat(argv[0], &st) < 0) {
		perror("stat dtbo");
		return 1;
	}

	buf = malloc(st.st_size);
	if (!buf) {
		perror("malloc");
		return 1;
	}

	fd_dtbo = open(argv[0], O_RDONLY);
	if (fd_dtbo < 0) {
		perror("open dtbo");
		free(buf);
		return 1;
	}

	if (read(fd_dtbo, buf, st.st_size) != st.st_size) {
		perror("read dtbo");
		close(fd_dtbo);
		free(buf);
		return 1;
	}
	close(fd_dtbo);

	fd_dev = open(DEVICE_PATH, O_WRONLY);
	if (fd_dev < 0) {
		perror("open " DEVICE_PATH);
		free(buf);
		return 1;
	}

	n = write(fd_dev, buf, st.st_size);
	if (n != st.st_size) {
		perror("write " DEVICE_PATH);
		close(fd_dev);
		free(buf);
		return 1;
	}

	printf("Overlay '%s' applied successfully (%zd bytes)\n", argv[0], n);

	close(fd_dev);
	free(buf);
	return 0;
}

int main(int argc, char *argv[])
{
	if (argc < 2) {
		usage(argv[0]);
		return 1;
	}

	const char *cmd = argv[1];

	if (strcmp(cmd, "apply") == 0) {
		return handle_apply(argc - 2, &argv[2]);
	} else if (strcmp(cmd, "list") == 0) {
		fprintf(stderr, "Error: 'list' command is not yet implemented.\n");
		return 1;
	} else if (strcmp(cmd, "remove") == 0) {
		fprintf(stderr, "Error: 'remove' command is not yet implemented.\n");
		return 1;
	} else {
		fprintf(stderr, "Unknown command: %s\n", cmd);
		usage(argv[0]);
		return 1;
	}

	return 0;
}
