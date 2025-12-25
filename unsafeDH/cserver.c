#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<time.h>
#include<arpa/inet.h>
#include<math.h>
#include<stdint.h>


struct parameters{
	uint64_t p;
	uint64_t g;
};

uint64_t modexp(uint64_t num, uint64_t exp, uint64_t mod) {
	uint64_t e = 0;
	uint64_t c = 1;
	while (e < exp) {
		e++;
		c = (c * num) % mod;
	}
	return c;
}

int main() {
	srand(time(NULL));
	int server_fd = socket(AF_INET, SOCK_STREAM, 0);

	int opt = 1;
	setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof opt);

	struct sockaddr_in addr = {0};
	addr.sin_family = AF_INET;
	addr.sin_port = htons(10101);
	addr.sin_addr.s_addr = INADDR_ANY;

	bind(server_fd, (struct sockaddr *)&addr, sizeof addr);

	listen(server_fd, 1);

	int client_fd = accept(server_fd, NULL, NULL);

	// srandom();
	uint64_t rnd = random();
	printf("random num: %lu\n", rnd);

	struct parameters params;
	params.p = random();
	params.g = random();
	printf("Parameters p, g: %lu, %lu\n", params.p, params.g);

	int bytes = send(client_fd, &params, sizeof params, 0);
	printf("Sent %d bytes\n", bytes);

	uint64_t serv_comb = modexp(params.g, rnd, params.p);
	printf("Applying params on rnd: %lu\n", serv_comb);

	bytes = send(client_fd, &serv_comb, sizeof serv_comb, 0);
	printf("Sent %d bytes\n", bytes);

	uint64_t client_comb;
	bytes = recv(client_fd, &client_comb, sizeof client_comb, 0);
	printf("Received %d bytes\n", bytes);

	printf("Received Client Combination: %lu\n", client_comb);

	uint64_t key = modexp(client_comb, rnd, params.p);
	printf("Final key: %lu\n", key);

	close(client_fd);
	close(server_fd);

	return 0;
}
