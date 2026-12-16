#include <stdio.h>
#include <curl/curl.h>

#define VERSION_NUMBER_MAJOR 0
#define VERSION_NUMBER_MINOR 1
#define VERSION_NUMBER_PATCH 1
#define VERSION_STRING "tyrie"

int main(void) {
	printf("chunky version v%d.%d.%d-%s\n", VERSION_NUMBER_MAJOR, VERSION_NUMBER_MINOR, VERSION_NUMBER_PATCH, VERSION_STRING);
	curl_global_init(CURL_GLOBAL_DEFAULT);
	CURLM *m = curl_multi_init();
	int worker_count = 4;
	char url[] = "https://fsn1-speed.hetzner.com/1GB.bin";
	CURL *worker[worker_count];
	for (int i = 0; i < (worker_count); i++) {
		worker[i] = curl_easy_init();
		curl_easy_setopt(worker[i], CURLOPT_URL, url);
	}
	CURL *h = curl_easy_init();
	curl_easy_setopt(h, CURLOPT_URL, url);
	curl_easy_setopt(h, CURLOPT_NOBODY, 1L);
	curl_easy_setopt(h, CURLOPT_FOLLOWLOCATION, 1L);
	curl_easy_perform(h);
	long long size;
	curl_easy_getinfo(h, CURLINFO_CONTENT_LENGTH_DOWNLOAD_T, &size);
	printf("%lld\n", size);
	long long bytes_recieved;
	long packet_size = size / worker_count;
	long long start;
	long long end;
	char range[64];
	for (int i = 0; i < worker_count; i++) {
		start = packet_size * i;
		end = packet_size * (i + 1);
		snprintf(range, sizeof range, "%lld-%lld", start, end);
		curl_easy_setopt(worker[i], CURLOPT_RANGE, range);
		curl_multi_add_handle(m, worker[i]);
	}
	int running;
	do {
		curl_multi_perform(m, &running);
		curl_multi_poll(m, NULL, 0, 1000, NULL);
	} while (running);
	for (int i = 0; i < worker_count; i++) {
		curl_multi_remove_handle(m, worker[i]);
		curl_easy_cleanup(worker[i]);
	}
	curl_easy_cleanup(h);
	curl_multi_cleanup(m);
	curl_global_cleanup();
	return 0;
}
