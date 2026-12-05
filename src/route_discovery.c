    if (list->count == list->capacity) {
        size_t new_capacity = list->capacity ? list->capacity * 2 : 16;

        if (new_capacity < list->capacity ||
            new_capacity > SIZE_MAX / sizeof(*list->routes))
            return -ENOMEM;

        struct ip_route *new_routes =
            realloc(list->routes, new_capacity * sizeof(*list->routes));

        if (!new_routes)
            return -ENOMEM;

        list->routes = new_routes;
        list->capacity = new_capacity;

        fprintf(stderr, "capacity: %zu, count: %zu\n",
                list->capacity, list->count);
    }
