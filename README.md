# TrajinarCatalogue
TrajinarCatalogue

1.
Добавим
transport_catalogue.cpp .h
инстанциируем его в main и попробуем собрать
требуется domain.cpp .h со структурами остановок и автобусов
добавляем geo.cpp .h для Coordinates
build OK

2.
Добавим и подготовим файлы
json_reader.cpp .h
которому нужен
json.cpp .h
request_hander.cpp .h
для handler-a добавляем
map_renderer.cpp .h
которому нужен
svg.cpp .h
build ОК
методы закомментированы
будем разкомментировать по мере их необходимости

3.
Даем catalaogue и renderer в reader не const ссылками;
Запускаем ReadInput
  которые обрабатывает base_requests, renders_settings, stat_requests если они есть
  ProcessBaseRequests заполняет catalogue db_
  ProcessRenderSettings заполняет настройки в render
  ProcessStatRequests c выключенным Print, так как вывод будет svg
build OK s10.t1.l14 test OK

4.
Добавляем вывод svg