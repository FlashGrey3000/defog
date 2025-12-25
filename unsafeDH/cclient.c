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
	int sock = socket(AF_INET, SOCK_STREAM, 0);

	struct sockaddr_in addr = {0};
	addr.sin_family = AF_INET;
	addr.sin_port = htons(10101);
	inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

	connect(sock, (struct sockaddr *)&addr, sizeof addr);

	// srandom();
	uint64_t rnd = random();
	printf("random num: %lu\n", rnd);

	struct parameters params;
	int bytes = recv(sock, &params, sizeof params, 0);
	printf("Received %d bytes\n", bytes);

	printf("Recieved parameters - p, g: %lu, %lu\n", params.p, params.g);

	uint64_t client_comb = modexp(params.g, rnd, params.p);
	printf("Created Client Combination: %lu\n", client_comb);

	uint64_t serv_comb;
	bytes = recv(sock, &serv_comb, sizeof serv_comb, 0);
	printf("Received %d bytes\n", bytes);

	bytes = send(sock, &client_comb, sizeof client_comb, 0);
	printf("Sent %d bytes\n", bytes);

	uint64_t key = modexp(serv_comb, rnd, params.p);
	printf("Final key: %lu\n", key);

	close(sock);

	return 0;
}
