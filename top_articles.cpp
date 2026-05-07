

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <curl/curl.h>

#include <nlohmann/json.hpp>
using json = nlohmann::json;

static size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* output) {
    size_t total = size * nmemb;
    output->append(static_cast<char*>(contents), total);
    return total;
}

std::string httpGet(const std::string& url) {
    CURL* curl = curl_easy_init();
    if (!curl) throw std::runtime_error("Failed to init curl");

    std::string response;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK)
        throw std::runtime_error(std::string("curl error: ") + curl_easy_strerror(res));

    return response;
}

struct Article {
    std::string name;
    int         num_comments;
};

std::vector<std::string> topArticles(int limit) {
    const std::string BASE = "https://jsonmock.hackerrank.com/api/articles?page=";

    std::vector<Article> articles;


    std::string body = httpGet(BASE + "1");
    json root = json::parse(body);

    int totalPages = root.value("total_pages", 1);

    auto processPage = [&](const json& pageJson) {
        if (!pageJson.contains("data") || !pageJson["data"].is_array()) return;
        for (const auto& item : pageJson["data"]) {
            // Determine article name
            std::string name;
            bool hasTitle      = item.contains("title")       && !item["title"].is_null()       && item["title"].is_string();
            bool hasStoryTitle = item.contains("story_title") && !item["story_title"].is_null() && item["story_title"].is_string();

            if (hasTitle)            name = item["title"].get<std::string>();
            else if (hasStoryTitle)  name = item["story_title"].get<std::string>();
            else                     continue; // skip

           
            int comments = 0;
            if (item.contains("num_comments") && !item["num_comments"].is_null())
                comments = item["num_comments"].get<int>();

            articles.push_back({name, comments});
        }
    };

    processPage(root);

    for (int page = 2; page <= totalPages; page++) {
        std::string pageBody = httpGet(BASE + std::to_string(page));
        json pageJson = json::parse(pageBody);
        processPage(pageJson);
    }

    std::sort(articles.begin(), articles.end(), [](const Article& a, const Article& b) {
        if (a.num_comments != b.num_comments)
            return a.num_comments > b.num_comments;   
        return a.name > b.name;                       
    });

    std::vector<std::string> result;
    int count = std::min(limit, (int)articles.size());
    for (int i = 0; i < count; i++)
        result.push_back(articles[i].name);

    return result;
}


int main() {
    int limit;
    std::cout << "Enter limit: ";
    std::cin >> limit;

    try {
        std::vector<std::string> top = topArticles(limit);
        for (const auto& name : top)
            std::cout << name << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
